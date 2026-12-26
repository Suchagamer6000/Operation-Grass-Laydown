# Credits

- **Human bodies, faces, skin textures, clothes, shoes and eyes** are derived from MakeHuman assets (Data Collection AB, Joel Palmius, Jonas Hauquier and the MakeHuman community, http://www.makehumancommunity.org), released under **CC0 1.0** (public domain dedication). Sources: the `makehuman` repository's CC0 asset data and the MH2 CC0 asset release. `tools/bake_people.py` re-dyes the clothes, paints hair and brows, poses the hands and packs everything into `assets/people.bin`. No MakeHuman program code is used.
- **stb_image.h** by Sean Barrett (public domain / MIT).
- **SDL2** (zlib licence).
- **Fonts**: Barlow Condensed, Saira Stencil One (SIL Open Font License, see FONT-LICENSE-OFL.txt).
- **Surfaces, foliage and scanned props** come from **Poly Haven** (https://polyhaven.com) and **ambientCG** (https://ambientcg.com), both **CC0 1.0** (public domain dedication). `tools/photo` holds the scripts that crop, tone and pack them into `assets/world.bin` and `assets/props.bin`, with the name of every asset used.
- Everything else, including weapons, buildings, vehicles, kit, hair, sound and music, is made by this project's own code.

## Libraries
meshoptimizer by Arseny Kapoulkine (MIT licence, src/meshopt/LICENSE.md) makes the distance versions of the models.

## Reference for the Saigon campaign
Looked at while modelling, not included in the game: photographs of Independence Palace (1967 and 2019) and of 22 Gia Long Street on Wikimedia Commons, and the Palace's own architecture page (dinhdoclap.gov.vn) for its height and lawn.

## Nintendo 3DS version
Built with devkitARM, libctru, citro3d and tex3ds (devkitPro, zlib licence). Its asset baker uses meshoptimizer (Arseny Kapoulkine, MIT) and xatlas (Jonathan Young, MIT). Nothing from Nintendo is included. What the Circle Pad Pro expects to hear was learned from [Red Viper](https://github.com/skyfloogle/red-viper) by Floogle and from the Azahar emulator; the code that speaks to it is this project's own.
