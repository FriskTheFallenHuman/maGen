/*
maGen, .mtr file generation utility for DOOM3
Copyright (C) 2004 Adam Konrad, napalm@chainsaw.cz

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/

#pragma once

#include <string>
#include <vector>
#include <cstdint>

// ---------------------------------------------------------------------------
// Simple image container — 3 (RGB) or 4 (RGBA) channels, top-to-bottom rows.
// Backed by stb_image / stb_image_write / stb_image_resize2.
// ---------------------------------------------------------------------------
struct Image {
	int					 width	  = 0;
	int					 height	  = 0;
	int					 channels = 0; // 3 = RGB, 4 = RGBA
	std::vector<uint8_t> pixels;

	bool				 valid() const { return width > 0 && height > 0 && !pixels.empty(); }
};

// Load any format stb_image supports (TGA, PNG, BMP, JPG, …)
Image loadImage( const std::string& path );

// Save as uncompressed TGA
bool  saveTGA( const std::string& path, const Image& img );

// Convert to greyscale RGB (3-channel)
Image toGreyscale( const Image& src );

// Resize so the longest side == targetSize (bilinear, aspect-ratio preserved).
// targetSize == 0 → returns a copy unchanged.
Image resize( const Image& src, int targetSize );
