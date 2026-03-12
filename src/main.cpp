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

int main( int argc, char* argv[] )
{
	// argc==1 means no arguments were passed
	const bool noArgs	= ( argc == 1 );
	const bool helpFlag = ( argc > 1 && std::string( argv[1] ) == "-?" );

	if( noArgs || helpFlag ) {
		std::cout << "maGen version " APP_VERSION_STRING "\n";
		std::cout << "bugs, comments, ideas? napalm@chainsaw.cz\n\n";
		std::cout << "Usage: maGen -b <mod directory>\n";
		std::cout << "             -d <texture directory>\n";
		std::cout << "             -m <material.mtr>\n";
		std::cout << "             -q <editorImage>\n";
		std::cout << "                0 - diffuse\n";
		std::cout << "                1 - localmap\n";
		std::cout << "                2 - specular\n";
		std::cout << "                note: when 1 or 2 does not exist, using 0 as default\n";
		std::cout << "             -h <heightMapHeight>\n\n";
		std::cout << "Example: maGen -b base -d base_floor -m base_floor.mtr -q 1 -h 2\n\n";
		std::cout << "This generates base_floor.mtr from textures in base_floor directory "
					 "with localmap as qer_editorimage and 2 as addnormals bumpmap height.\n";
		return 0;
	}

	if( argc >= 4 ) {
		InputOutput iO;

		std::string basedirectory;
		std::string directory;
		std::string materialFile;
		int			editorImage		= 0;
		int			heightMapHeight = 5;

		// Parse flag/value pairs
		for( int i = 1; i < argc; i += 2 ) {
			if( i + 1 >= argc ) {
				std::cerr << "ERROR: Missing value for switch " << argv[i] << "\n";
				return 1;
			}

			std::string flag  = argv[i];
			std::string value = argv[i + 1];

			if( flag == "-b" )
				basedirectory = value;
			else if( flag == "-d" )
				directory = value;
			else if( flag == "-m" )
				materialFile = value;
			else if( flag == "-q" )
				editorImage = std::stoi( value );
			else if( flag == "-h" )
				heightMapHeight = std::stoi( value );
			else {
				std::cerr << "ERROR: Switch " << flag << " is invalid.\n";
				return 1;
			}
		}

		try {
			iO.setBaseDir( basedirectory );

			if( !iO.getFiles( directory ) ) {
				std::cerr << "ERROR: Directory " << directory << " does not exist.\n";
				return 1;
			}

			iO.writeMaterials( materialFile, editorImage, heightMapHeight );
		} catch( const std::exception& e ) {
			std::cerr << "ERROR: The process failed: " << e.what() << "\n";
			return 1;
		}
	} else {
		std::cerr << "ERROR: Insufficient number of parameters.\n";
		return 1;
	}

	return 0;
}
