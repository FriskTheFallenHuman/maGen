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
#include <string>
#include <stdexcept>

static void printHelp()
{
	std::cout << "maGen version " APP_VERSION_STRING "\n";
	std::cout << "Material Generator for DOOM3\n";
	std::cout << "bugs, comments, ideas? napalm@chainsaw.cz\n\n";
	std::cout << "THIS TOOL MUST BE INSTALLED IN YOUR DOOM3 DIRECTORY!\n\n";
	std::cout << "Texture naming convention:\n";
	std::cout << "  _ed.tga    editor image\n";
	std::cout << "  _d.tga     diffusemap\n";
	std::cout << "  _local.tga localmap (normalmap)\n";
	std::cout << "  _b.tga     bumpmap (heightmap)\n";
	std::cout << "  _s.tga     specularmap\n";
	std::cout << "  _add.tga   colormap (additive blend)\n\n";
	std::cout << "Usage:\n";
	std::cout << "  --moddir <directory>         mod directory (default: base)\n";
	std::cout << "  --texturedir <directory>     texture sub-directory to scan\n";
	std::cout << "  --materialfile <file.mtr>    output material filename\n";
	std::cout << "  --mtrtype <type>             surface type (plastic, metal, stone, etc)\n";
	std::cout << "  --editorimage <value>\n";
	std::cout << "       0 - diffuse (default)\n";
	std::cout << "       1 - localmap\n";
	std::cout << "       2 - specular\n";
	std::cout << "       3 - _ed.tga\n";
	std::cout << "       note: falls back to diffuse when chosen map does not exist\n";
	std::cout << "  --editorimagesize <size>     resize editor image to this (longest side)\n";
	std::cout << "                               0 = no resizing, default = 256\n";
	std::cout << "  --bumpmapheight <height>     heightmap() strength (default: 5)\n";
	std::cout << "  --createbumpmaps <0|1>       generate _b.tga from diffuse greyscale\n\n";
	std::cout << "Example:\n";
	std::cout << "  maGen --moddir base --texturedir base_floor --materialfile base_floor.mtr\n";
	std::cout << "        --mtrtype stone --editorimage 1 --editorimagesize 256\n";
	std::cout << "        --bumpmapheight 4 --createbumpmaps 1\n";
}

int main( int argc, char* argv[] )
{
	if( argc == 1 || ( argc > 1 && std::string( argv[1] ) == "--help" ) ) {
		printHelp();
		return 0;
	}

	// Need at least --texturedir and --materialfile (plus their values = 4 extra args)
	if( argc < 5 ) {
		std::cerr << "ERROR: Insufficient number of parameters. Use --help for usage.\n";
		return 1;
	}

	InputOutput iO;

	std::string texturedir;
	std::string materialFile;
	int			editorImage		= 0;
	int			editorImageSize = 256;
	int			heightMapHeight = 5;
	bool		createBumpmaps	= false;

	// Parse --flag value pairs
	for( int i = 1; i < argc; i += 2 ) {
		if( i + 1 >= argc ) {
			std::cerr << "ERROR: Missing value for flag " << argv[i] << "\n";
			return 1;
		}

		const std::string flag	= argv[i];
		const std::string value = argv[i + 1];

		if( flag == "--moddir" )
			iO.setBaseDir( value );
		else if( flag == "--texturedir" )
			texturedir = value;
		else if( flag == "--materialfile" )
			materialFile = value;
		else if( flag == "--mtrtype" )
			iO.setMtrType( value );
		else if( flag == "--editorimage" )
			editorImage = std::stoi( value );
		else if( flag == "--editorimagesize" )
			editorImageSize = std::stoi( value );
		else if( flag == "--bumpmapheight" )
			heightMapHeight = std::stoi( value );
		else if( flag == "--createbumpmaps" )
			createBumpmaps = ( std::stoi( value ) != 0 );
		else {
			std::cerr << "ERROR: Unknown flag: " << flag << "\n";
			return 1;
		}
	}

	if( texturedir.empty() || materialFile.empty() ) {
		std::cerr << "ERROR: --texturedir and --materialfile are required.\n";
		return 1;
	}

	iO.setEditorImageSize( editorImageSize );
	iO.setCreateBumpmaps( createBumpmaps );

	try {
		if( !iO.getFiles( texturedir ) ) {
			std::cerr << "ERROR: Texture directory '" << texturedir << "' does not exist.\n";
			return 1;
		}

		iO.writeMaterials( materialFile, editorImage, heightMapHeight );
	} catch( const std::exception& e ) {
		std::cerr << "ERROR: The process failed: " << e.what() << "\n";
		return 1;
	}

	return 0;
}
