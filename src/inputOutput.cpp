/*
maGen, .mtr file generation utility for DOOM3
Copyright (C) 2004 Adam Konrad, napalm@chainsaw.cz

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/

#include "inputOutput.h"
#include "imageUtils.h"
#include "version.h"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <algorithm>

namespace fs = std::filesystem;

// -----------------------------------------------------------------------------
// Constructor
// -----------------------------------------------------------------------------
InputOutput::InputOutput() :
	basepath( "base" ),
	doommaterials( "materials" ),
	doomtextures( "textures" ),
	mtrType( "" ),
	editorImageSize( 256 ),
	createBumpmaps( false )
{
}

// -----------------------------------------------------------------------------
// setBaseDir - changes the "mod" directory from "base" to "my_mod" for example
// -----------------------------------------------------------------------------
void InputOutput::setBaseDir( const std::string& directory )
{
	basepath = directory;
}

// -----------------------------------------------------------------------------
// setMtrType - changes the material type
// -----------------------------------------------------------------------------
void InputOutput::setMtrType( const std::string& type )
{
	mtrType = type;
}

// -----------------------------------------------------------------------------
// setEditorImageSize - changes the editor image size
// -----------------------------------------------------------------------------
void InputOutput::setEditorImageSize( int size )
{
	editorImageSize = size;
}

// -----------------------------------------------------------------------------
// setCreateBumpmaps - creates a basic normal map from a diffuse
// 
// -----------------------------------------------------------------------------
void InputOutput::setCreateBumpmaps( bool enabled )
{
	createBumpmaps = enabled;
}

// ---------------------------------------------------------------------------
// relPath — helper that strips "<basepath>/" from the front of a full path.
// ---------------------------------------------------------------------------
std::string InputOutput::relPath( const std::string& fullPath ) const
{
	size_t prefixLen = basepath.length() + 1;
	if( fullPath.length() > prefixLen )
		return fullPath.substr( prefixLen );
	return fullPath;
}

// -----------------------------------------------------------------------------
// parseDiffuse - Returns true when the file is a .tga whose stem ends in "_d".
// -----------------------------------------------------------------------------
bool InputOutput::parseDiffuse( const std::string& file )
{
	// Must end in ".tga"
	const std::string ext = ".tga";
	if( file.length() < ext.length() || file.substr( file.length() - ext.length() ) != ext ) {
		return false;
	}

	// Strip extension, then check for "_d" suffix
	std::string		  stem	 = file.substr( 0, file.length() - ext.length() );
	const std::string suffix = "_d";

	return stem.length() >= suffix.length() && stem.substr( stem.length() - suffix.length() ) == suffix;
}

// -----------------------------------------------------------------------------
// getFiles - Scans <basepath>/textures/<directory> for diffuse (_d.tga) files.
// -----------------------------------------------------------------------------
bool InputOutput::getFiles( const std::string& directory )
{
	fs::path fullPath = fs::path( basepath ) / doomtextures / directory;

	if( !fs::exists( fullPath ) || !fs::is_directory( fullPath ) )
		return false;

	for( const auto& entry : fs::directory_iterator( fullPath ) ) {
		if( !entry.is_regular_file() )
			continue;

		// Normalise to forward slashes
		std::string filePath = entry.path().string();
		std::replace( filePath.begin(), filePath.end(), '\\', '/' );

		if( parseDiffuse( filePath ) )
			baseFiles.push_back( filePath );

		std::cout << "File: " << filePath << "\n";
	}
	return true;
}

// ---------------------------------------------------------------------------
// makeEditorImage — creates a (possibly resized) _ed.tga from the chosen map.
//   editorImage: 0=diffuse, 1=localmap, 2=specular, 3=existing _ed.tga
// ---------------------------------------------------------------------------
void InputOutput::makeEditorImage( const std::string& file, int editorImage )
{
	// Determine source path
	std::string srcPath;
	switch( editorImage ) {
		case 1:
			if( fs::exists( file + "_local.tga" ) )
				srcPath = file + "_local.tga";
			else
				srcPath = file + "_d.tga";
			break;
		case 2:
			if( fs::exists( file + "_s.tga" ) )
				srcPath = file + "_s.tga";
			else
				srcPath = file + "_d.tga";
			break;
		case 3:
			if( fs::exists( file + "_ed.tga" ) )
				srcPath = file + "_ed.tga";
			else
				srcPath = file + "_d.tga";
			break;
		default: // 0
			srcPath = file + "_d.tga";
			break;
	}

	if( !fs::exists( srcPath ) ) {
		std::cerr << "makeEditorImage: source not found: " << srcPath << "\n";
		return;
	}

	Image img = loadImage( srcPath );
	if( !img.valid() ) {
		std::cerr << "makeEditorImage: failed to load " << srcPath << "\n";
		return;
	}

	Image			  out	   = resize( img, editorImageSize ); // editorImageSize==0 → copy
	const std::string destPath = file + "_ed.tga";

	if( saveTGA( destPath, out ) )
		std::cout << "  Created editor image: " << destPath << " (" << out.width << "x" << out.height << ")\n";
	else
		std::cerr << "makeEditorImage: failed to save " << destPath << "\n";
}

// ---------------------------------------------------------------------------
// makeBumpmap — converts _d.tga to greyscale and saves as _b.tga
// ---------------------------------------------------------------------------
void InputOutput::makeBumpmap( const std::string& file )
{
	const std::string srcPath  = file + "_d.tga";
	const std::string destPath = file + "_b.tga";

	if( !fs::exists( srcPath ) ) {
		std::cerr << "makeBumpmap: diffuse not found: " << srcPath << "\n";
		return;
	}

	Image img = loadImage( srcPath );
	if( !img.valid() ) {
		std::cerr << "makeBumpmap: failed to load " << srcPath << "\n";
		return;
	}

	Image grey = toGreyscale( img );

	if( saveTGA( destPath, grey ) )
		std::cout << "  Created bumpmap: " << destPath << "\n";
	else
		std::cerr << "makeBumpmap: failed to save " << destPath << "\n";
}

// -----------------------------------------------------------------------------
// writeMaterials - Writes a .mtr file to <basepath>/materials/<materialFile>.
// -----------------------------------------------------------------------------
void InputOutput::writeMaterials( const std::string& materialFile, int editorImage, int heightMapHeight )
{
	// Ensure materials directory exists
	fs::path matsDir = fs::path( basepath ) / doommaterials;
	if( !fs::exists( matsDir ) )
		fs::create_directories( matsDir );

	fs::path	  filePath = matsDir / materialFile;
	std::ofstream out( filePath );
	if( !out.is_open() ) {
		std::cerr << "ERROR: Could not open output file: " << filePath << "\n";
		return;
	}

	out << "//This file was created with maGen Version " << APP_VERSION_STRING << "\n";

	for( const std::string& baseFile : baseFiles ) {
		// Strip trailing "_d.tga"
		std::string file = baseFile.substr( 0, baseFile.length() - 6 );
		std::string rel	 = relPath( file );

		// --- Optional pre-pass: generate derived images ---
		if( createBumpmaps && !fs::exists( file + "_b.tga" ) )
			makeBumpmap( file );

		if( editorImageSize >= 0 )
			makeEditorImage( file, editorImage );

		// --- Write material block ---
		out << "\n";
		out << rel << "\n";
		out << "{\n";

		// --- mtrtype ---
		if( !mtrType.empty() )
			out << "\tsurfaceParm " << mtrType << "\n\n";

		// --- qer_editorimage ---
		// When we generated an _ed.tga (editorImageSize >= 0), always reference it.
		// Otherwise fall back to the chosen map.
		if( editorImageSize >= 0 && fs::exists( file + "_ed.tga" ) ) {
			out << "\tqer_editorimage " << rel << "_ed.tga\n";
		} else {
			switch( editorImage ) {
				default:
				case 0:
					out << "\tqer_editorimage " << rel << "_d.tga\n";
					break;
				case 1:
					if( fs::exists( file + "_local.tga" ) )
						out << "\tqer_editorimage " << rel << "_local.tga\n";
					else
						out << "\tqer_editorimage " << rel << "_d.tga\n";
					break;
				case 2:
					if( fs::exists( file + "_s.tga" ) )
						out << "\tqer_editorimage " << rel << "_s.tga\n";
					else
						out << "\tqer_editorimage " << rel << "_d.tga\n";
					break;
				case 3:
					if( fs::exists( file + "_ed.tga" ) )
						out << "\tqer_editorimage " << rel << "_ed.tga\n";
					else
						out << "\tqer_editorimage " << rel << "_d.tga\n";
					break;
			}
		}

		out << "\n";

		// --- diffusemap ---
		out << "\tdiffusemap " << rel << "_d.tga\n";

		// --- bumpmap ---
		if( fs::exists( file + "_local.tga" ) && fs::exists( file + "_b.tga" ) ) {
			out << "\tbumpmap addnormals(" << rel << "_local.tga"
				<< ", heightmap(" << rel << "_b.tga, " << heightMapHeight << "))\n";
		} else if( fs::exists( file + "_local.tga" ) ) {
			out << "\tbumpmap " << rel << "_local.tga\n";
		}

		// --- specularmap ---
		if( fs::exists( file + "_s.tga" ) )
			out << "\tspecularmap " << rel << "_s.tga\n";

		// --- additive colour blend ---
		if( fs::exists( file + "_add.tga" ) ) {
			out << "\t{\n";
			out << "\t\tblend add\n";
			out << "\t\tmap " << rel << "_add.tga\n";
			out << "\t\tcolored\n";
			out << "\t}\n";
		}

		out << "}\n";
	}

	out.close();
	std::cout << "Wrote: " << filePath << "\n";
	std::cout << "editorImage: " << editorImage << "\n";
	std::cout << "heightMapHeight: " << heightMapHeight << "\n";
	if( !mtrType.empty() )
		std::cout << "mtrType: " << mtrType << "\n";
}
