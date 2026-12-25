# Operation Grass Laydown - Nintendo 3DS

Version 2.1

Two CIAs. Install with FBI (or any CIA installer) on a console running custom firmware such as Luma3DS.

| File | For | Memory mode |
|---|---|---|
| `OperationGrassLaydown-3DS.cia` | Original 3DS, 3DS XL, 2DS | 80 MB |
| `OperationGrassLaydown-New3DS.cia` | New 3DS, New 3DS XL, New 2DS XL | 178 MB, 804 MHz, L2 cache |

They have different title IDs, so both can be installed. In the larger memory modes the console restarts itself when a game opens or closes; that is normal.

**Sound:** if you have ever run the DSP1 homebrew (it creates `sd:/3ds/dspfirm.cdc`) the game uses the DSP. If not, it falls back to CSND by itself. The options page says which one is in use.

**First start:** the game checks the graphics chip one step at a time and shows it on the lower screen. If a step ever freezes, the screen names it, and the next start draws that part a safer way. Hold SELECT while the game starts to run the check again.

## Controls
| | |
|---|---|
| Circle Pad | Move. Push it all the way forward to run |
| A B X Y | Look right, down, up, left. Hold longer to turn faster |
| L / R | Aim / shoot |
| D-pad up | Use: take a gun, take ammunition, hold to revive |
| D-pad left / right / down | Reload / grenade / crouch |
| START / SELECT | Pause / next page on the lower screen |
| New 3DS only | C-Stick also looks, ZL / ZR also aim and shoot |

The lower screen has your loadout and ammunition, a map, and the options. Everything on it works by touch or D-pad.

## New in 2.1
- **A voice above Sparrow.** An O-1 Bird Dog pilot talks to you through the third mission of the campaign, calls out where each attack comes from, and is hit just before the last one.
- **Bird Dog Hill** follows from it: the next morning, 31 January 1968.
- **Better men beside you.** Several different people instead of one, on a texture sheet of their own, with more polygons than the enemy. Vietnamese in Saigon.

2.1 installs over 2.0 and keeps your settings and progress.

## The Road East (campaign)
The day before Kestrel Hill, and the reason it was attacked. Pleiku, 30 January 1968: the truce ends a day early.

1. **The Dirt Road.** First light, a roadblock on the red road east of the city. Hold it until nobody could, then run.
2. **The Outskirts.** The same afternoon, house to house, with the town burning behind you.
3. **Sparrow.** Night. A bunker, a mortar with no rounds and a hill at your back. The trucks have stopped, flares are the only light, and later they come over the hill as well. Nobody is meant to hold this one. When Sparrow stops answering, the next hill west is Kestrel, and you can walk straight into that battle.

**The voice above Sparrow.** An O-1 Bird Dog circles over the third stage. You hear him and never see him. He tells you which side the next attack is really coming from, and flies lower each time to see through the smoke. Just before the last attack the ground answers. Where he comes down is **Bird Dog Hill**: that battle is now set on the next morning, 31 January 1968, and you are the pilot. (O-1s of the real 219th Aviation Company, the "Headhunters", flew reconnaissance over Pleiku and Kontum provinces. This pilot is invented.)

Short films between the stages use the game's own soldiers. Men who live come with you to the next stage; so do your guns.

| | Original 3DS | New 3DS |
|---|---|---|
| Men beside you | 5 | 8 |
| Attackers at once | up to 46 | up to 80 |
| Waves | smaller | about half as big again |
| Also | | mortar fire, longer films, denser ground and grass |

(Pleiku really was attacked in the early hours of 30 January, a day before most of the country. Sparrow, Kestrel and everyone with a name are invented.)

## Your side
The men beside you have their own texture sheet, about twice the detail of the enemy's, and more polygons. They are different men: a sergeant with a moustache and a cigarette, one bareheaded with a goatee, one with a light beard, army glasses and a boonie hat, and on the New 3DS a fourth. In Saigon your men are Vietnamese.

## The ground
- **Kestrel Hill, 31 January 1968.** The first small base, moved to the top of its hill. Alone or with a squad of three; one of them always walks the wire.
- **Bird Dog Hill, 31 January 1968.** You, an M2 Carbine and your burning O-1. Hold ten waves and a helicopter comes. Then you may stay.
- **Saigon, 29 April 1975.** The last road in. Highway 1 from the north, a basic barricade across it, a ditch down each side, and the city burning on the horizon behind you. You and eight ARVN soldiers, or up to four players and four soldiers. Each attack is bigger than the last until it reaches **60 men on an Original 3DS or 90 on a New 3DS**. From then on the attacks stay that size and **nobody sends any more ammunition**: the crates are empty and nothing comes between attacks. The other guns by the barricade are your last reserve. There is no helicopter. (The city, the date and the shortage are real; this particular roadblock is invented.)

**Local wireless:** up to 4 players, no router needed. Original and New 3DS consoles can play together. Empty places on Kestrel and in Saigon are filled by soldiers. If anyone in a Saigon game is on an Original 3DS, the limit is 60 for everybody. Every console should run the same version. The campaign is played alone.

## How it fits
Core 0 runs the fight and the picture. Core 1 runs all sound mixing inside the 30% the system allows. At most 48 enemies are alive at once on the hills, 60 (Original) or 90 (New) in Saigon. Soldiers are the PC version's, shrink-wrapped to 730 triangles (1750 on New 3DS) with two simpler versions for distance, and their movement is pre-recorded and blended by the GPU. Every wall, sandbag and crate shares one compressed texture atlas; light and shadow are ray-traced once, on a PC, and baked in. All enemies follow one shared path map. Everything off screen is skipped, and detail drops by itself if a frame runs late.

## Building
`./build.sh` needs devkitPro's `3ds-dev`, plus `makerom` (Project_CTR) and `bannertool` (set `MAKEROM` and `BANNERTOOL` if they are not on the path). The baked assets are in `assets/`. `bake/` is the PC tool that makes them from the PC version. `tests/test.cpp` checks the game code on a PC: `g++ -std=gnu++17 -O2 tests/test.cpp source/game.cpp -o t && ./t assets/old assets/new`.

Uses libctru, citro3d and tex3ds (devkitPro, zlib licence). The baker uses meshoptimizer and xatlas (MIT). People: MakeHuman, CC0.
