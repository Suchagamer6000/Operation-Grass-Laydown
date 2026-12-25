# Everything needed to download is in the downloads folder

# OPERATION GRASS LAYDOWN

**PC Version 2.0, Revision 2**

**North of Pleiku, Vietnam. Saturday 27 January 1973.** In Paris they have just signed the end of the war. The ceasefire starts at 0800 tomorrow, and whoever is standing on a hill at eight o'clock keeps it. Yours is an invented outpost called Osprey: a blockhouse the French poured in 1953, a wall that is mostly sandbags because nobody ever stopped shooting at it, half an aid station, and a handful of men. (The deadline and the scramble for ground before it, the "War of the Flags", are real.)

A first-person wave-survival shooter in C++17 and x86-64 assembly. It aims for the look of the 2006-2010 console shooters and contains nothing taken from them. Buildings, weapons, vehicles, landscape, sound and music are made by the code. Surfaces, foliage and many small props are public-domain (CC0) photographs and scans from Poly Haven and ambientCG, and the people start from MakeHuman's CC0 bodies, faces and clothes, re-dyed and fitted with period kit; see `docs/CREDITS.md`.

## Play

- **Windows:** double-click `grass-laydown.exe`. It is one file with nothing to install. (SmartScreen may warn because the file is unsigned: *More info > Run anyway*.)
- **Linux:** `sudo apt install libsdl2-2.0-0`, then `./grass-laydown`.
- Needs a 64-bit PC with OpenGL 3.3 (roughly 2010 or newer).

| Key | Action | Key | Action |
|---|---|---|---|
| WASD, mouse | move, look | R | reload |
| Left / right mouse | fire / aim down sights | G (hold) | cook a grenade, release to throw |
| Shift | sprint | V | rifle butt |
| Space | jump, climb sandbags | F | ammo, swap rifles, man the M60 or the recoilless rifle, hold to revive |
| C | crouch | Tab | scoreboard |
| Z or Ctrl | prone | F3 / F11 / F12 | performance / fullscreen / screenshot |

## Rifles

You start with the M16A1. Rifle stands in the hut, the bunker and the ammunition shed hold others; press **F** to swap, and yours stays behind.

- **M14** - 20 rounds, semi-automatic, two hits to the body.
- **M1D Garand** - the scoped sniper Garand: 8 rounds, one hit to the body, 2.6x scope with a post reticle, and the clip that goes *ping* when it is empty.
- **M2 Carbine** - 30 rounds, fast and light. There is exactly one, beside the burning Bird Dog on the east hill (normal map only).

One jeep inside the north wall still has a working **M40 106 mm recoilless rifle**: six rounds, refilled at any ammunition crate and after every wave.

## Operation Grass Steel

**Fire Support Base Steel, Route 14, Kontum Province. Late April 1972.** The Easter Offensive has brought tanks into the Central Highlands and the camp at Tan Canh has just been overrun with T-54s inside the wire. Steel is a small, raw, eight-month-old base: a bulldozed berm and ditch, timber bunkers, two dug-in shipping containers, a tent and a steel-plank landing pad. (Tan Canh and the tanks are real. Base Steel is invented.)

There is **no infantry on this map, only armour**, and rifles do nothing to it. You have:

- **M72 LAW** - light, fast rocket, flat flight, one shot per tube. On Hardened and above a few of them are duds.
- **M20 Super Bazooka** - slower rocket with more drop, hits harder. On the racks.
- **A jeep with a Super Bazooka** (south side, ten rockets) and **a jeep with an M40** (north side, six rounds). Press **F** beside them.

| Hull | What to know |
|---|---|
| T-54 | About five LAWs through the front, two through the side or stern |
| PT-76 | Light. One good flank hit |
| BTR-50 | No cannon, but its machine gun keeps your head down |

Aim down the tube: the sight has marks for 50, 100 and 150 metres. Low hits on the side can knock a track off; the crew keeps fighting. Tank turrets turn slowly, so keep moving. Ignore them and they will drive in through the gates. Boone, Reyes, Tran and Kowalski carry launchers here too. Works alone, with the squad, and with 8 players over Wi-Fi.

![The road into Saigon](docs/screenshots/08-saigon-into-the-city.png)

## Downloads
| File | For |
|---|---|
| [Windows](downloads/Operation-Grass-Laydown-Windows.zip) | 64-bit Windows PC, version 2.0 revision 2 |
| [Linux](downloads/Operation-Grass-Laydown-Linux.tar.gz) | 64-bit Linux PC, version 2.0 revision 2 |
| [Original 3DS / 2DS](downloads/OperationGrassLaydown-3DS.cia) | version 2.0 revision 2, see [3ds/README.md](3ds/README.md) |
| [New 3DS / New 2DS XL](downloads/OperationGrassLaydown-New3DS.cia) | version 2.0 revision 2, see [3ds/README.md](3ds/README.md) |

More pictures are in [docs/screenshots](docs/screenshots).

## New in revision 2

- **Real materials.** Walls, ground, planks, sacking, brick, asphalt, leaves and grass are photographs of the real thing now. Up close the same photograph comes back finer, so a wall in your face still has grain.
- **Real objects.** Scanned ammunition crates and cans, oil drums, jerrycans, tyres, suitcases, beds, furniture and rocks. Sandbags are sewn, tied and slumped. New Honda Cubs, Renault 4CV taxis, cyclos, louvred shutters and iron balconies for Saigon.
- **New light.** Clear air, blue sky, strong sun, light bouncing off the ground, contact shadows from Medium up. The Palace stands in the morning sun it had.
- **Soldiers you can tell apart.** Regulation haircuts, moustaches, goatees, light beards, boonie hats, headbands, army glasses, cigarettes, field dressings, towels, dog tags, different builds and skin. Boone, Reyes, Tran and Kowalski always look like themselves.
- **Less memory again:** see "Memory and speed".
- **A quieter screen:** smaller titles, and names only where you are looking.

## New in version 2.0

- **The Saigon Campaign:** three missions with cutscenes (below).
- **The people were rebuilt:** shirts and shoulders to the size of real men, helmets that fit, rifles held at the low ready with the butt by the shoulder, stubble, dirt, sweat, faded cloth, and faces shaded by the helmet brim.
- **Play with anyone, anywhere:** host an online server from your own computer and send friends a join code (below).
- **The civilians were redone:** white blouses and dark trousers, hats that stay on, bundles, children, a proper run. Fire on them and the game stops you: this will not be tolerated. Three times and you are relieved of command; each attack you hold wins one back.
- **Everybody hostile in Saigon wears a uniform,** as most of them did by 1975, so you can tell who is who.
- **The hill is called Osprey now.** Kestrel Hill belongs to the 3DS version, where it has a story of its own.
- **Half the memory or less,** and roughly half the triangles, with a picture that is all but identical. See "Memory and speed".

## The Saigon Campaign

Three missions with cutscenes between them, played alone with your men beside you. 29 and 30 April 1975. You carry several guns: **1 to 6**, the mouse wheel or **Q** change weapon, and **F** at a rack adds that gun to what you carry. Space skips a cutscene.

1. **Saigon Outskirt.** Highway 1, a barricade, two ditches and **16 men**. The attacks grow to 90; at the fifth the last supply truck has gone. When every gun you carry is empty, or you are about to die, a jeep comes up the road from the city and an officer orders everybody in. (In the first attack your men can still pick you up.) You ride into Saigon.
2. **Urban Chaos.** The street in front of 22 Gia Long Street with **24 men**. Civilians run for the gate through your line while Viet Cong infantry and armour come down three streets. The CIA keeps you supplied, so ammunition never runs out. Six attacks. Lose 20 civilians and the mission is over. Watch your fire.
3. **Palace.** The front lawn of Independence Palace with **32 men** carrying a mix of every weapon. The supplies stop at the second attack and the men run out one by one. There is no way to win this one.

**How close to the real places?** The Palace is modelled from photographs taken in 1967 and 2019 and its published height of 26 m: rubble podium, slate ground floor, 22 bays, three rows of "stone bamboo" screens, the double balcony and the flared pavilion. The lawn follows the 1967 picture and the published 102 m. 22 Gia Long Street (the Pittman Apartments, where the famous helicopter picture was taken) follows photographs of its facade and lift shaft, with the cathedral's spires behind it. The surrounding streets are typical of the city, not copies of particular blocks, and distances between places are shortened. No photograph is used in the game.

**What is invented:** the roadblock, the street battle and the stand on the lawn, and everyone with a name. By most accounts the Palace itself was not fought over. **What is real:** Xuan Loc, the airlift from the roofs, and the tanks at the Palace gates on 30 April.

## Memory and speed

Measured at 1080p on a computer without a graphics card, where everything counts as main memory: **Medium about 295 to 325 MB, High about 345 to 375 MB**. An empty window alone takes 103 MB there. A real graphics driver will differ. Turn on the performance readout in the options to see memory, graphics data and what the culling is doing, or run with `--frames 60 --mem` for a full breakdown.

- **Culling:** view-frustum, then software occlusion (walls are drawn into a tiny 256x128 depth buffer on the CPU) for buildings, ground, grass, people, vehicles, props and smoke. Shadow maps skip everything whose shadow cannot land on something you can see.
- **Distance detail:** every piece of a map has two lighter versions for distance and two for shadow maps, sharing the same vertices. No surface moves by more than about a pixel. Zooming a scope brings the detail back.
- **Stamps:** anything that appears many times (sandbags, crates, scooters, shutters) is stored once and drawn many times. One more sandbag costs 32 bytes.
- **Textures** are unpacked one layer at a time and block-compressed (BC1, BC3, BC5): a quarter to an eighth of the size. Art baked into the program is handed back to the system once it has been read.
- **Only one map in memory,** and only on the graphics card. Tanks, trucks and helicopters are built only for the maps that use them.

## Playing online

**To host:** Multiplayer, *Who can join: Online*, HOST ONLINE. The game asks your router to open a port (UPnP or NAT-PMP), finds out what address the internet sees, and shows a **join code** such as `A414B-82DEV-130K6`. Send it to your friends. Your computer is the server: when you leave, the game ends and the port is closed again.

**To join:** Multiplayer, type or paste the code, JOIN. Joining in the middle of a battle works too.

**If someone cannot get in:** after a few seconds their screen shows a code of their own. They read it to you and you type it under *Let a friend in*, so both sides knock at once. This gets through most routers. A few mobile and shared connections block everything; then one of the others should host.

Good to know: the host's internet address is inside the code, so only give it to people you trust. To learn that address the game sends one tiny question to a public address service (Google's or Cloudflare's STUN server) and nothing else. Strangers without the code are ignored. If Windows asks about the firewall, allow it. Forwarding UDP port 19830 by hand also works.

## Modes

- **Squad.** Four AI squadmates. A director scores the threat on each side from enemies somebody has *actually seen* and sends three of them to the heaviest push. The fourth always walks the perimeter, stops to fight what he finds, and radios it in. If he falls, another man takes the route. Squadmates can be revived, and they can revive you.
- **Independent.** Only you. Enemies have to see or hear you. Crouch or go prone in wheat and grass and they lose you; sprinting and firing give you away. Hide for too long and the search tightens around you.
- **Local multiplayer.** Up to 8 players on one Wi-Fi, in either mode. One player picks *Host a game*; it shows up by itself on the others' screens, or they type the IP shown in the lobby. Friends can join mid-battle. If nobody can see the host, allow the game through the host's firewall (UDP port 19830). Guest and school Wi-Fi often blocks devices from seeing each other.

## Performance options

| Mode | Render scale | Textures | Shadows | Grass | Extras | Distance |
|---|---|---|---|---|---|---|
| Potato | 70% | 128 | blob | off | - | 80 m |
| Low | 85% | 256 | 1 cascade | sparse | bloom, bump-mapped models | 120 m |
| Medium | 100% | 256 | 2 cascades | medium | + normal maps, FXAA, depth of field | 190 m |
| High | 100% | 512 | 3 cascades | dense | + ambient occlusion, sun shafts | 280 m |
| Ultra | 100% | 512 | 3 x 3072 | full | + 4x MSAA | 360 m |

Every setting can also be changed by itself. There are three maps: **Osprey** (384 m), **Osprey small** (176 m, fewer enemies, for weak PCs) and **Operation Grass Steel** (384 m). Render distance is a slider, and fog can be thin, dynamic weather, heavy or custom. Thick fog also pulls in the draw distance, so it runs faster, and it shortens how far enemies can see. *Look* switches the colour grade: Modern '07, Gritty '45, Classic Glow, Neutral.

**Occlusion culling:** each frame the CPU draws the nearest walls into a tiny 256x128 depth buffer and skips anything fully hidden behind them, on top of frustum and distance culling.

## Assembly

`src/kestrel.asm` (NASM, SSE2; also embeds `assets/people.bin`) holds the hottest loops: matrix multiply, frustum culling, occlusion raster and test, bullet-versus-box tests, audio mixing, particles and the packet hash. `src/asm_ref.cpp` has plain C++ versions, used on non-x86 CPUs and as the yardstick in the tests.

## Build

```
sudo apt install g++ cmake nasm libsdl2-dev libgl-dev
cmake -S . -B build && cmake --build build -j
./build/grass-laydown
ctest --test-dir build -j3       # assembly, 8-player LAN, armour, campaign, online and graphics tests (the last checks that culling changes nothing you can see, and the memory budget)
```
Windows from Linux: `tools/build-windows.sh <SDL2-mingw>/x86_64-w64-mingw32`.

Command line: `--squad --solo --small --normal --steel --mission 1-3 --preset 0-4 --look 0-3 --host --join IP --bot`.

Fonts: Barlow Condensed and Saira Stencil One (SIL Open Font License, see `docs/`). SDL2 is under the zlib license.

## Nintendo 3DS
There is a separate version for the Original and New 3DS in `3ds/`; see `3ds/README.md`.
