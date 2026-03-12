/*
maGen, .mtr file generation utility for DOOM3
Copyright (C) 2004 Adam Konrad, napalm@chainsaw.cz

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/

// stb implementation macros — defined ONCE here, never in headers
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define STB_IMAGE_RESIZE_IMPLEMENTATION
#include "stb_image_resize2.h"

#include "imageUtils.h"

#include <iostream>
#include <algorithm>
#include <cmath>

// ---------------------------------------------------------------------------
// loadImage
// ---------------------------------------------------------------------------
Image loadImage( const std::string& path )
{
	int		 w, h, srcChannels;
	// Always load as RGB (3) or RGBA (4) depending on source
	uint8_t* data = stbi_load( path.c_str(), &w, &h, &srcChannels, 0 );

	if( !data ) {
		std::cerr << "imageUtils: failed to load '" << path << "': " << stbi_failure_reason() << "\n";
		return {};
	}

	Image img;
	img.width	 = w;
	img.height	 = h;
	img.channels = srcChannels;
	img.pixels.assign( data, data + static_cast<size_t>( w ) * h * srcChannels );

	stbi_image_free( data );
	return img;
}

// ---------------------------------------------------------------------------
// saveTGA
// ---------------------------------------------------------------------------
bool saveTGA( const std::string& path, const Image& img )
{
	if( !img.valid() ) {
		std::cerr << "imageUtils: cannot save invalid image to '" << path << "'\n";
		return false;
	}

	const int ok = stbi_write_tga( path.c_str(), img.width, img.height, img.channels, img.pixels.data() );

	if( !ok )
		std::cerr << "imageUtils: failed to write '" << path << "'\n";

	return ok != 0;
}

// ---------------------------------------------------------------------------
// toGreyscale  (BT.601 luminance, always outputs 3-channel RGB)
// ---------------------------------------------------------------------------
Image toGreyscale( const Image& src )
{
	if( !src.valid() )
		return {};

	Image out;
	out.width	 = src.width;
	out.height	 = src.height;
	out.channels = 3;
	out.pixels.resize( static_cast<size_t>( src.width ) * src.height * 3 );

	const int numPixels = src.width * src.height;
	for( int i = 0; i < numPixels; ++i ) {
		const uint8_t* p	  = src.pixels.data() + i * src.channels;
		const uint8_t  lum	  = static_cast<uint8_t>( 0.299f * p[0] + 0.587f * p[1] + 0.114f * p[2] + 0.5f );
		out.pixels[i * 3 + 0] = lum;
		out.pixels[i * 3 + 1] = lum;
		out.pixels[i * 3 + 2] = lum;
	}
	return out;
}

// ---------------------------------------------------------------------------
// resize  (longest side → targetSize, aspect ratio preserved)
// ---------------------------------------------------------------------------
Image resize( const Image& src, int targetSize )
{
	if( !src.valid() )
		return {};

	if( targetSize <= 0 )
		return src; // copy unchanged

	const int maxDim = std::max( src.width, src.height );
	if( maxDim <= targetSize )
		return src; // already within target — no upscaling

	const float scale = static_cast<float>( targetSize ) / static_cast<float>( maxDim );
	const int	dstW  = std::max( 1, static_cast<int>( std::round( src.width * scale ) ) );
	const int	dstH  = std::max( 1, static_cast<int>( std::round( src.height * scale ) ) );

	Image		out;
	out.width	 = dstW;
	out.height	 = dstH;
	out.channels = src.channels;
	out.pixels.resize( static_cast<size_t>( dstW ) * dstH * src.channels );

	// stbir_resize_uint8_srgb handles both 3 and 4 channel images correctly
	stbir_resize_uint8_srgb( src.pixels.data(),
		src.width,
		src.height,
		0,
		out.pixels.data(),
		dstW,
		dstH,
		0,
		static_cast<stbir_pixel_layout>( src.channels ) // STBIR_RGB=3, STBIR_RGBA=4
	);

	return out;
}
