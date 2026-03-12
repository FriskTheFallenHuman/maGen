maGen version 1.0
++++++++++++++++++++++

THIS TOOL MUST BE INSTALLED IN YOUR DOOM3 DIRECTORY!
NOT IN THE BASE OR ELSEWHERE!

IT ALSO REQUIRES .NET FRAMEWORK.

maGen = material Generator

This tool is for batch generation of material files for DOOM3.
In order to create material files, you'll need to follow naming conventions for
your textures.

My convention is taken from id's:

diffusemap files must end with: _d.tga
localmap files must end with:	_local.tga
bumpmap files must end with:	_b.tga
specular files must end with:	_s.tga
colormap files must end with:	_add.tga

With your textures named like this, you can use my tool to generate .mtr file.

++!!!+++++++++++++++++
Once you generated .mtr file and made some changes to it, DO NOT RUN this tool
again on same .mtr file! It'd rewrite your file and you'd loose you changes!
(maybe I'll fix this later on request...)
++!!!+++++++++++++++++

Example
++++++++++++++++++++++

You'll run maGen.exe like this:
maGen.exe -b base -d foo -m bar.mtr -q 1 -h 4

Your /base/textures/foo directory will contain some textures named by above convention.
My tool will generate /base/materials/bar.mtr, it'll contain script for each texture 
from your directory. qer_editorimage will be the localmap of your texture and if you
have some bumpmaps, it will use height of 4 as default parameter for the heightmap 
function. Voila!

This tool is open-source. http://www.chainsaw.cz/tools

Adam "Napalm" Konrád
napalm@chainsaw.cz
http://www.napalm.cz
http://www.chainsaw.cz