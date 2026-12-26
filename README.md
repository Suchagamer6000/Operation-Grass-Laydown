# Operation Grass Laydown

**Version 3.1 for PC, 3.4 for Original Nintendo 3DS / 2DS, 3.3 for New Nintendo 3DS**

![A street in Saigon, 30 April 1975](docs/screenshots/3.0-pc-saigon-street.jpg)

**North of Pleiku, Vietnam. Saturday 27 January 1973.** In Paris they have just signed the end of the war. The ceasefire starts at 0800 tomorrow, and whoever is standing on a hill at eight o'clock keeps it. Yours is an invented outpost called Osprey: a blockhouse the French poured in 1953, a wall that is mostly sandbags because nobody ever stopped shooting at it, half an aid station, and a handful of men. (The deadline and the scramble for ground before it, the "War of the Flags", are real.)

A first-person wave-survival shooter in C++17 and x86-64 assembly. It aims for the look of the 2006-2010 console shooters and contains nothing taken from them. Buildings, weapons, vehicles, landscape, sound and music are made by the code. Surfaces, foliage and many small props are public-domain (CC0) photographs and scans from Poly Haven and ambientCG, and the people start from MakeHuman's CC0 bodies, faces and clothes, re-dyed and fitted with period kit; see `docs/CREDITS.md`.

The Nintendo 3DS versions tell their own story, five years earlier, on a hill called Kestrel.

## Downloads

| File | For |
|---|---|
| [Windows](downloads/Operation-Grass-Laydown-Windows.zip) | 64-bit Windows PC, version 3.1 |
| [Linux](downloads/Operation-Grass-Laydown-Linux.tar.gz) | 64-bit Linux PC, version 3.1 |
| [Original 3DS / 2DS](downloads/OperationGrassLaydown-3DS.cia) | Original 3DS, 3DS XL and 2DS with custom firmware, version 3.4, with Circle Pad Pro support |
| [New 3DS / New 2DS XL](downloads/OperationGrassLaydown-New3DS.cia) | New 3DS, New 3DS XL and New 2DS XL with custom firmware, version 3.3 |

On PC everybody in a multiplayer game needs version 3.1. On the consoles 3.0 and everything after it play together; the host's version decides how the enemy fights.

**Contents:** [What 3.0 is about](#what-30-is-about) - [PC version](#pc-version) - [Original 3DS and 2DS](#original-3ds-and-2ds) - [New 3DS](#new-3ds) - [Both 3DS versions](#both-3ds-versions) - [Building it](#building-it) - [Update history](#update-history)

## What 3.0 is about

War is not an adventure, and the game no longer treats it as one. Nothing cheers when a man dies. The light is that of the war games of 2008 on PC, and of the PlayStation 2 on the 3DS: one muted tint to a map, dark middles, and fire the only vivid thing left. The men are tired, muddy and all different; the places they fight over are full of what people left behind.

On both, there is a second set of maps, **the War of the Flags**: Monday 29 January 1973, the first morning after the ceasefire, when ARVN and Viet Cong units were already fighting again over who held which hill and road. All the older maps are still there.

| | |
|---|---|
| ![Bird Dog, 1973](docs/screenshots/3.0-pc-bird-dog-1973.jpg) | ![The road into Saigon](docs/screenshots/3.0-pc-saigon-road.jpg) |
| ![Your squad](docs/screenshots/3.0-pc-squad.jpg) | ![Who you are up against](docs/screenshots/3.0-pc-enemy.jpg) |

# PC version

### Play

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

### Rifles

You start with the M16A1. Rifle stands in the hut, the bunker and the ammunition shed hold others; press **F** to swap, and yours stays behind.

- **M14** - 20 rounds, semi-automatic, two hits to the body.
- **M1D Garand** - the scoped sniper Garand: 8 rounds, one hit to the body, 2.6x scope with a post reticle, and the clip that goes *ping* when it is empty.
- **M2 Carbine** - 30 rounds, fast and light. There is exactly one, beside the burning Bird Dog on the east hill (normal map only).

One jeep inside the north wall still has a working **M40 106 mm recoilless rifle**: six rounds, refilled at any ammunition crate and after every wave.

### Operation Grass Steel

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

### The Saigon Campaign

Three missions with cutscenes between them, played alone with your men beside you. 29 and 30 April 1975. You carry several guns: **1 to 6**, the mouse wheel or **Q** change weapon, and **F** at a rack adds that gun to what you carry. Space skips a cutscene.

1. **Saigon Outskirt.** Highway 1, a barricade, two ditches and **16 men**. The attacks grow to 90; at the fifth the last supply truck has gone. When every gun you carry is empty, or you are about to die, a jeep comes up the road from the city and an officer orders everybody in. (In the first attack your men can still pick you up.) You ride into Saigon.
2. **Urban Chaos.** The street in front of 22 Gia Long Street with **24 men**. Civilians run for the gate through your line while Viet Cong infantry and armour come down three streets. The CIA keeps you supplied, so ammunition never runs out. **Hold the street through wave 6 and you fall back to the palace**; the screen counts them. Lose 20 civilians and the mission is over. Watch your fire.
3. **Palace.** The front lawn of Independence Palace with **32 men** carrying a mix of every weapon. The supplies stop at the second attack and the men run out one by one. There is no way to win this one.

**How close to the real places?** The Palace is modelled from photographs taken in 1967 and 2019 and its published height of 26 m: rubble podium, slate ground floor, 22 bays, three rows of "stone bamboo" screens, the double balcony and the flared pavilion. The lawn follows the 1967 picture and the published 102 m. 22 Gia Long Street (the Pittman Apartments, where the famous helicopter picture was taken) follows photographs of its facade and lift shaft, with the cathedral's spires behind it. The surrounding streets are typical of the city, not copies of particular blocks, and distances between places are shortened. No photograph is used in the game.

**What is invented:** the roadblock, the street battle and the stand on the lawn, and everyone with a name. By most accounts the Palace itself was not fought over. **What is real:** Xuan Loc, the airlift from the roofs, and the tanks at the Palace gates on 30 April.

### New in PC 3.1

- **No more flickering lights.** Two causes, both on every graphics card. A shiny surface seen exactly head on made the sum for its gleam impossible, and the glow around bright things turned that one bad pixel into a white blob that jumped about as you moved. And fires queued behind the muzzle flash of every rifle on the map for the six lights the game can show, so they went dark whenever men fired. Fires have places of their own now and fade in and out.
- **Chrome no longer sparkles** in the distance.
- **Nothing floats.** Over a thousand creepers in the jungle maps hung in the air beside their trees; they hang from the branches now. The Bird Dog's bent propeller is back on its nose, not 56 m above the hill. Beds and tables have legs, water tanks stand on something.
- Two new tests look after it: `tests/floating_test.cpp` and `tests/light_test.cpp`.

### New in PC 3.0

- **Three new maps: the War of the Flags.** Monday 29 January 1973, the first morning after the ceasefire, when ARVN and Viet Cong units were already fighting again over who held which hill and road. *Kestrel 1973*, *Bird Dog 1973* and *The Palm Road 1973* are jungle ground with real plants: palms, canopy trees, bamboo, banana and fern. You fight beside ARVN soldiers. The dates and the fighting over flags are real; the three places are invented. The older maps are all still there.
- **The light of 2008.** Captures of World at War, Black Ops and Call of Duty 4 were measured, and the picture was tuned toward those numbers: about half the old colour, one tint to a map, dark middles, pale worn highlights. Fire is the only vivid thing left. Options > Graphics > Look has the old picture as *Full colour*.
- **War damage on every map:** shell scars, blood, burnt and splintered timber, roofing blown off, burst sandbags, brass and empty magazines where men have been firing, and the dead under ponchos.
- **Soldiers who have been out for days:** mud caked up the shins with a torn edge, knees, seats and elbows ground in, spatter, sweat, faces nobody has washed.
- **Rifles that have been used.** Edges rubbed down to bare steel in patches, rust and dirt where a rag does not reach, wood gone dark and dull where hands hold it. The plastic shine is gone. (The M16's stock and handguard really are fibreglass; they are scuffed and matte now.)
- **Men, not mannequins.** They stand with their weight on one leg, slump, look about, and carry a rifle four different ways; hips and shoulders move against each other when they walk. Jaws, cheeks, noses and brows differ from man to man, and nobody has slept.
- **What they carry:** rice tubes across the chest, stick grenades, leaves pushed into helmet nets and packs, flashlights, smoke grenades, taped knives.
- **Places somebody lives in:** field radios, telephone wire between positions, rucksacks, stretchers, cooking fires, washing lines, hammocks, rifles laid beside the dead, thousands of fallen leaves. The howitzer at Osprey has its breech, sight, hinges, rivets and spent brass.
- **The Saigon campaign, rebuilt to the same standard.** The road in: shelled houses still smoking, palms, and everything the people running past dropped. The street: shell holes down to the brick, soot, broken glass, sagging wires, burnt embassy papers, and the uniforms ARVN soldiers took off and left behind on 30 April 1975 (that happened). The palace: a lawn torn up by tank tracks, fallen railings.
- **Found things,** scattered differently on every map: a rifle and helmet over a grave, a spirit shrine, a guitar, a doll, a shaving mirror on a post, a card game nobody finished, a letter and broken spectacles, a transistor radio, boots drying on sticks, a mine sign.
- **Nothing cheers any more.** No bell and no points on the screen when a man dies. The feed names only your own dead. The radio says what the morning was like.

### Modes

- **Squad.** Four AI squadmates. A director scores the threat on each side from enemies somebody has *actually seen* and sends three of them to the heaviest push. The fourth always walks the perimeter, stops to fight what he finds, and radios it in. If he falls, another man takes the route. Squadmates can be revived, and they can revive you.
- **Independent.** Only you. Enemies have to see or hear you. Crouch or go prone in wheat and grass and they lose you; sprinting and firing give you away. Hide for too long and the search tightens around you.
- **Local multiplayer.** Up to 8 players on one Wi-Fi, in either mode. One player picks *Host a game*; it shows up by itself on the others' screens, or they type the IP shown in the lobby. Friends can join mid-battle. If nobody can see the host, allow the game through the host's firewall (UDP port 19830). Guest and school Wi-Fi often blocks devices from seeing each other.

### Playing online

**To host:** Multiplayer, *Who can join: Online*, HOST ONLINE. The game asks your router to open a port (UPnP or NAT-PMP), finds out what address the internet sees, and shows a **join code** such as `A414B-82DEV-130K6`. Send it to your friends. Your computer is the server: when you leave, the game ends and the port is closed again.

**To join:** Multiplayer, type or paste the code, JOIN. Joining in the middle of a battle works too.

**If someone cannot get in:** after a few seconds their screen shows a code of their own. They read it to you and you type it under *Let a friend in*, so both sides knock at once. This gets through most routers. A few mobile and shared connections block everything; then one of the others should host.

Good to know: the host's internet address is inside the code, so only give it to people you trust. To learn that address the game sends one tiny question to a public address service (Google's or Cloudflare's STUN server) and nothing else. Strangers without the code are ignored. If Windows asks about the firewall, allow it. Forwarding UDP port 19830 by hand also works.

### Performance options

| Mode | Render scale | Textures | Shadows | Grass | Extras | Distance |
|---|---|---|---|---|---|---|
| Potato | 70% | 128 | blob | off | - | 80 m |
| Low | 85% | 256 | 1 cascade | sparse | bloom, bump-mapped models | 120 m |
| Medium | 100% | 256 | 2 cascades | medium | + normal maps, FXAA, depth of field | 190 m |
| High | 100% | 512 | 3 cascades | dense | + ambient occlusion, sun shafts | 280 m |
| Ultra | 100% | 512 | 3 x 3072 | full | + 4x MSAA | 360 m |

Every setting can also be changed by itself. There are nine maps: **Osprey** (384 m), **Osprey small** (176 m, fewer enemies, for weak PCs), **Operation Grass Steel** (384 m), the three of the War of the Flags, and the three of the Saigon Campaign. Render distance is a slider, and fog can be thin, dynamic weather, heavy or custom. Thick fog also pulls in the draw distance, so it runs faster, and it shortens how far enemies can see. *Look* switches the colour grade: War, 2008 (the one the game is made for), Gritty '45, Classic Glow, Full colour.

**Occlusion culling:** each frame the CPU draws the nearest walls into a tiny 256x128 depth buffer and skips anything fully hidden behind them, on top of frustum and distance culling.

### Memory and speed

Measured at 1080p on a computer without a graphics card, where everything counts as main memory: **Medium about 295 to 400 MB, High about 385 to 415 MB**, depending on the map, and up to 440 MB for a moment while one loads. An empty window alone takes 103 MB there. A real graphics driver will differ. Turn on the performance readout in the options to see memory, graphics data and what the culling is doing, or run with `--frames 60 --mem` for a full breakdown.

On real machines: **50 to 60 frames a second on Ultra** with a GeForce GT 1030, a Core i7-2600S from 2011 and 8 GB of DDR3. A GeForce RTX 4090 was tried as well.

- **Culling:** view-frustum, then software occlusion (walls are drawn into a tiny 256x128 depth buffer on the CPU) for buildings, ground, grass, people, vehicles, props and smoke. Shadow maps skip everything whose shadow cannot land on something you can see.
- **Distance detail:** every piece of a map has two lighter versions for distance and two for shadow maps, sharing the same vertices. No surface moves by more than about a pixel. Zooming a scope brings the detail back.
- **Stamps:** anything that appears many times (sandbags, crates, scooters, shutters) is stored once and drawn many times. One more sandbag costs 32 bytes.
- **Textures** are unpacked one layer at a time and block-compressed (BC1, BC3, BC5): a quarter to an eighth of the size. Art baked into the program is handed back to the system once it has been read.
- **Only one map in memory,** and only on the graphics card. Tanks, trucks and helicopters are built only for the maps that use them.

# Original 3DS and 2DS

![Original 3DS](docs/screenshots/3.0-original-3ds.png)

For the Original 3DS, 3DS XL and 2DS: a console from 2011 with 80 MB for the game and a graphics chip that has no pixel shaders. It runs at **30 frames a second** in the emulator, on every map, with up to 48 enemies alive on the hills and 60 in Saigon.

- **Video memory worked the way PlayStation 2 games worked it.** The six megabytes beside the graphics chip hold whatever paints most of the screen at the moment, and pictures change places between two frames when you take up another rifle or the enemy reaches the wall.
- **Half the work for the same soldier.** Models are stored so that the chip reuses the corners it has just worked out. What that saved went back into rounder men and twice the things lying about.
- **Ground at twice the sharpness** where the fighting is, with stones, boot prints and leaves in it.
- **It looks after itself:** if a frame runs late, detail draws in a little; if there is time left over, it goes up by as much as 30%.

## New in 3.1: Circle Pad Pro

![The Circle Pad Pro in the options, and aiming with it](docs/screenshots/3.1-circle-pad-pro.png)

Look around with the second Circle Pad, as on the C-Stick of a New 3DS, aim with ZL and shoot with ZR or the accessory's own R.

1. Attach the Circle Pad Pro.
2. In the game: **Options > Circle Pad Pro > On**. It says *Searching*, then *Connected*. The choice is remembered.

The game reads the calibration stored in the accessory. If it is taken off or its battery runs out, all the normal buttons carry on working, a trigger that was held is let go, and it connects again by itself when it is back. It is off until you turn it on.

It is made for the Original 3DS and the 3DS XL (each has its own model). Nintendo never supported it on the 2DS, whose shape does not fit it. The New 3DS has the C-Stick, ZL and ZR built in and does not need it.

## Installing

Install `OperationGrassLaydown-3DS.cia` with FBI on a console running custom firmware such as Luma3DS. It installs over older versions and keeps your settings and scores.

# New 3DS

![New 3DS](docs/screenshots/3.0-new-3ds.png)

For the New 3DS, New 3DS XL and New 2DS XL. It has a file of its own, because the faster processor and the larger memory (178 MB for the game) are put to use:

| | Original 3DS / 2DS | New 3DS |
|---|---|---|
| Frame rate | 30 | **Quality** 30, or **Fast** 60, switched in the options at any time |
| Polygons in a soldier, close by | about 2,100 enemy, 2,800 friend | about 3,450 enemy, 4,800 friend |
| Attackers at once in Saigon | 60 | 90 |
| Attackers at once in the campaign | 46 | 80 |
| Men beside you in the campaign | 5 | 8 |
| Edges smoothed | twice | four times |
| Also | | mortar fire, longer films, details in sight from further off, C-Stick and ZL / ZR |

Install `OperationGrassLaydown-New3DS.cia`. Both files can be on one console; they have different title IDs.

# Both 3DS versions

![The banner on the HOME menu](docs/screenshots/3ds-banner.png)

**New in 3.4 (Original) and 3.3 (New 3DS): if you have 3.0 or later, please update.**

- **Scrambled screens and freezes are fixed.** Versions 3.0 to 3.2 (3.0 and 3.1 on the New 3DS) ran into a flaw of the 3DS graphics chip. Switch the console off and on once after using one of them: the chip stays confused until then. Found and confirmed on a real 2DS.
- **Nothing floats any more.** Boots, helmets, signs and spirit houses have their posts and legs back, and the heap of loose parts in the middle of every map is gone.
- **The speed counter also shows what is left over** of both processors, the graphics chip and all three kinds of memory.

**New in 3.2 (Original) and 3.1 (New 3DS):**

- **Crouching no longer makes you invisible.** The enemy often could not see a man crouched behind sandbags who was looking straight at them, and aimed into the bags when they could. Now whoever you can see over the wall can usually see you. Crouching is still worth it: about a quarter fewer hits, where it used to be half.
- **A new icon and banner** for the HOME menu, made from the game's own soldiers.

- **Six battles:** Kestrel Hill, Bird Dog Hill and Saigon (1968 and 1975), and the same three grounds as jungle on 29 January 1973.
- **The Road East,** a campaign in three stages about the day before Kestrel Hill, 30 January 1968. It can be played on either set of maps.
- **Local wireless for up to 4 players,** Original and New consoles together, no router needed.
- **First start:** the game checks the graphics chip one step at a time. If a step ever freezes, the next start draws that part a safer way.

| Control | Action |
|---|---|
| Circle Pad | Move. Push it all the way forward to run |
| A B X Y | Look |
| L / R | Aim / shoot |
| C-Stick, ZL / ZR | Look, aim / shoot. New 3DS, or a Circle Pad Pro |
| D-pad up | Use, take ammunition, hold to revive |
| D-pad left / right / down | Reload / grenade / crouch |
| START / SELECT | Pause / next page on the lower screen |

**Tested on a real 2DS:** the picture of the Original version. Everything else, the New 3DS version and the Circle Pad Pro among it, was tested in an emulator, which cannot measure the real graphics chip, so the frame rates here are the emulator's. If something looks wrong on your console, please open an issue with a photo; turn on the speed counter in the options first.

Everything else, the history behind the maps and how it all fits: **[3ds/README.md](3ds/README.md)**.

# Building it

## PC

```
sudo apt install g++ cmake nasm libsdl2-dev libgl-dev
cmake -S . -B build && cmake --build build -j
./build/grass-laydown
ctest --test-dir build -j3       # assembly, 8-player LAN, armour, campaign, online and graphics tests (the last checks that culling changes nothing you can see, and the memory budget)
```
Windows from Linux: `tools/build-windows.sh <SDL2-mingw>/x86_64-w64-mingw32`.

Command line: `--squad --solo --small --normal --steel --mission 1-3 --preset 0-4 --look 0-3 --host --join IP --bot`.

Fonts: Barlow Condensed and Saira Stencil One (SIL Open Font License, see `docs/`). SDL2 is under the zlib license.

**Nintendo 3DS:** `3ds/build.sh`, with devkitPro; see [3ds/README.md](3ds/README.md).

## Assembly

`src/kestrel.asm` (NASM, SSE2; also embeds `assets/people.bin`) holds the hottest loops: matrix multiply, frustum culling, occlusion raster and test, bullet-versus-box tests, audio mixing, particles and the packet hash. `src/asm_ref.cpp` has plain C++ versions, used on non-x86 CPUs and as the yardstick in the tests.

# Update history

Every published version, newest first. Dates are when it came to this page.

## PC version

| Version | What changed |
|---|---|
| **3.1**, 26 December 2026 | **Flickering lights fixed,** and distant chrome no longer sparkles. Floating creepers, a propeller, beds, tables and tanks put where they belong. |
| **3.0**, 26 December 2026 | **The War of the Flags:** three new jungle maps set on 29 January 1973, the older ones stay. The Saigon Campaign rebuilt, with the wave 6 goal on the screen. The muted light of the war games of 2008. Worn rifles, muddy men who stand and walk like men, war damage and found things on every map. No bell, points or jokes when a man dies. |
| **2.0, revision 2**, 25 December 2026 | Photographed surfaces and scanned objects. Sandbags, motorbikes, taxis and shop fronts remodelled. New light and sky. Hair, hats, glasses and builds, so that no two soldiers look alike. Less memory on every setting. |
| **2.0**, 25 December 2026 | **The Saigon Campaign:** Saigon Outskirt, Urban Chaos and Palace, with films between them. Online play with a join code. Soldiers and civilians rebuilt. About half the memory. The first hill is called Osprey from here on. |
| **First version**, 25 December 2026 | Osprey and Operation Grass Steel. Alone, with a squad, or up to 8 players on one network. |

## Original 3DS and 2DS version

| Version | What changed |
|---|---|
| **3.4**, 26 December 2026 | **Scrambled screens and freezes fixed** (3.0 to 3.2 had them). Nothing floats any more, and the heap of loose parts in the middle of every map is gone. The speed counter shows how much of the console is left over. |
| **3.2**, 26 December 2026 | Enemies can see and hit a crouching man. New icon and banner. |
| **3.1**, 26 December 2026 | Circle Pad Pro. |
| **3.0**, 26 December 2026 | The three grounds again as jungle, 29 January 1973; the campaign on either set. Smoother edges, real shadows, photographed surfaces, smoke, fire and Hueys on the horizon. Darker light and mud on everybody. Reloading takes the magazine out. A compass, and a speed counter. |
| **2.1**, 25 December 2026 | An O-1 Bird Dog pilot talks you through the third mission. Better and more varied men beside you. |
| **2.0**, 25 December 2026 | **The Road East,** a campaign in three stages. |
| **1.3**, 25 December 2026 | First version on this page: Kestrel Hill, Bird Dog Hill and Saigon, alone, with a squad, or 4 players over local wireless. |

3.3 was a test version and was never published for the original consoles.

## New 3DS version

| Version | What changed |
|---|---|
| **3.3**, 26 December 2026 | **The cause of scrambled screens and freezes fixed** (3.0 and 3.1 had it). Nothing floats any more. The speed counter shows how much of the console is left over. |
| **3.1**, 26 December 2026 | Enemies can see and hit a crouching man. New icon and banner. |
| **3.0**, 26 December 2026 | Everything in 3.0 for the Original, and **Graphics: Quality** at 30 pictures a second or **Fast** at 60. Finer surfaces and skies, sharper ground, four-fold edge smoothing, more detail in sight. |
| **2.1**, 25 December 2026 | The same as 2.1 for the Original. |
| **2.0**, 25 December 2026 | The Road East, with more men, more attackers, mortars and longer films than the Original. |
| **1.3**, 25 December 2026 | First version on this page. |

3.2 was a test version and was never published for the New 3DS.

More detail on every 3DS version: [3ds/README.md](3ds/README.md). Pictures are in [docs/screenshots](docs/screenshots). Credits for the photographs, scans and people the game is built from: [docs/CREDITS.md](docs/CREDITS.md).
