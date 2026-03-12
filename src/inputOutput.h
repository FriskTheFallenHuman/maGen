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

class InputOutput
{
public:
	InputOutput();

	void setBaseDir( const std::string& directory );
	bool getFiles( const std::string& directory );
	void writeMaterials( const std::string& materialFile, int editorImage, int heightMapHeight );

private:
	std::string				 basepath;		// e.g. "base"
	std::string				 doommaterials; // "materials"
	std::string				 doomtextures;	// "textures"

	std::vector<std::string> baseFiles; // replaces C# ArrayList

	bool					 parseDiffuse( const std::string& file );
	std::string				 relPath( const std::string& fullPath ) const; // strips basepath prefix
};
