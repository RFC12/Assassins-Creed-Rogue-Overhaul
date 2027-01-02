#!/bin/sh
# Ubuntu: apt install gcc-mingw-w64-x86-64
set -e; cd "$(dirname "$0")"; O=../payload/plugins; F="-O2 -s -shared -static -std=gnu11 -Wl,--no-insert-timestamp"
v(){ printf '1 VERSIONINFO\nFILEVERSION 2,12,1,38\nPRODUCTVERSION 2,12,1,38\nFILEOS 0x4\nFILETYPE 0x2\nBEGIN\nBLOCK "StringFileInfo"\nBEGIN\nBLOCK "040904b0"\nBEGIN\nVALUE "CompanyName","HaDezOG"\nVALUE "FileDescription","%s"\nVALUE "FileVersion","2.12.1 Revision 38"\nVALUE "ProductName","Rogue Overhaul"\nVALUE "LegalCopyright","MIT"\nVALUE "OriginalFilename","%s"\nEND\nEND\nBLOCK "VarFileInfo"\nBEGIN\nVALUE "Translation",0x409,1200\nEND\nEND\n' "$1" "$2" > v.rc; x86_64-w64-mingw32-windres v.rc -O coff -o v.o; }
(cd fondo && python3 genera.py)
v "Map, HUD and menus for Assassin's Creed Rogue" AC-Rogue-Menu-Background.asi
x86_64-w64-mingw32-gcc $F -Wl,--image-base,0x2b0000000 fondo/fondo.c v.o -o $O/AC-Rogue-Menu-Background.asi -lole32 -lwindowscodecs -lgdi32
x86_64-w64-mingw32-windres -J res menu.res -O coff -o menu.o
x86_64-w64-mingw32-gcc $F -Wl,--image-base,0x2c0000000 gen/trucos.c menu.o -o $O/AC-Rogue-Cheats.asi -lgdi32 -ldxguid -lole32
[ $O = ../payload/plugins ] && { v "Controllers for Assassin's Creed Rogue" AC-Rogue-Controller.asi; x86_64-w64-mingw32-g++ -O2 -s -shared -static -std=c++20 -Wl,--no-insert-timestamp,--image-base,0x2d8000000 ../mando.cpp v.o -o $O/AC-Rogue-Controller.asi -lhid -lcfgmgr32; }
rm -f v.rc v.o menu.o; sha256sum $O/AC-Rogue-Menu-Background.asi $O/AC-Rogue-Cheats.asi
