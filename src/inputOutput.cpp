/*
maGen, .mtr file generation utility for DOOM3
Copyright (C) 2004 Adam Konrad, napalm@chainsaw.cz

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/

#include "inputOutput.h"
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
	doomtextures( "textures" )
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
// relPath — helper that strips "<basepath>/" from the front of a full path.
// -----------------------------------------------------------------------------
std::string InputOutput::relPath( const std::string& fullPath ) const
{
	size_t prefixLen = basepath.length() + 1; // +1 for the separator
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

// -----------------------------------------------------------------------------
// writeMaterials - Writes a .mtr file to <basepath>/materials/<materialFile>.
// -----------------------------------------------------------------------------
void InputOutput::writeMaterials( const std::string& materialFile, int editorImage, int heightMapHeight )
{
	fs::path	  filePath = fs::path( basepath ) / doommaterials / materialFile;

	std::ofstream out( filePath );
	if( !out.is_open() ) {
		std::cerr << "ERROR: Could not open output file: " << filePath << "\n";
		return;
	}

	out << "//This file was created with maGen Version " << APP_VERSION_STRING << "\n";

	for( const std::string& baseFile : baseFiles ) {
		// Strip trailing "_d.tga"
		std::string file = baseFile.substr( 0, baseFile.length() - 6 );
		std::string rel	 = relPath( file ); // path relative to basepath, used in .mtr output

		out << "\n";
		out << rel << "\n";
		out << "{\n";

		// --- qer_editorimage ---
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
		}

		out << "\n";

		// --- diffusemap ---
		out << "\tdiffusemap " << rel << "_d.tga\n";

		// --- bumpmap ---
		if( fs::exists( file + "_local.tga" ) && fs::exists( file + "_b.tga" ) ) {
			out << "\tbumpmap addnormals(" << rel << "_local.tga"
				<< ", heightmap(" << rel << "_b.tga, " << heightMapHeight << "))\n";
		} else if( fs::exists( file + "_local.tga" ) ) {
			out << "\tbumpmap " << ( relPath( file ) + "_local.tga" ) << "\n";
		}

		// --- specularmap ---
		if( fs::exists( file + "_s.tga" ) )
			out << "\tspecularmap " << ( file + "_s.tga" ) << "\n";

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
	std::cout << "editorImage: " << editorImage << " heightMapHeight: " << heightMapHeight << "\n";
}
