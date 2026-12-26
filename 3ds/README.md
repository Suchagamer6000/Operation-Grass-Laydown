# Operation Grass Laydown - Nintendo 3DS

Version 3.4 (Original 3DS), 3.3 (New 3DS)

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
| New 3DS, or Circle Pad Pro | C-Stick or second Circle Pad also looks, ZL / ZR also aim and shoot |

The lower screen has your loadout and ammunition, a map, and the options. Everything on it works by touch or D-pad.

## New in 3.4 (Original 3DS) and 3.3 (New 3DS)

- **No four-bit picture in video memory.** A picture of four bits a pixel (ETC1, A4, L4) that lies in video memory and is read through texture unit 1 upsets the PICA200: every texture is read wrongly, in other programs too, until the console is switched off, or the chip stops. It is listed at [3dbrew, GPU pitfalls](https://www.3dbrew.org/wiki/GPU/Pitfalls), and no emulator shows it. Since 3.0 the wall atlas and the shine on the rifles did exactly that. `four()` in `source/gfx.cpp` now keeps all such pictures in main memory; video memory holds the ground, plants, smoke and skies.
- The wait after a copy to video memory really waits. The library's own is satisfied by the signal the last screen left behind and came back after 58 of 1216 microseconds on a real 2DS.
- **Nothing floats.** `tube()` in the map baker ignored where the object it belonged to stood, so posts, sticks and wheels of everything lay in one heap at the middle of the map. `tests/floating.cpp` looks for anything on a map that rests on nothing: Kestrel had 82 such things, now it has 4.
- `vramtest/` is a small program that tests video memory on a real console by itself.
- The speed counter shows what is left over. An original console has about 43 MB of ordinary memory that the game does not use yet.

## New in 3.2 (Original 3DS) and 3.1 (New 3DS)

- **The enemy can fight a crouching man.** They looked for him along the half-metre cover grid, which swallows anyone low behind sandbags; when that says no, they now ask the real walls from their own eye height, as the player's bullets always have. They aim over the bags instead of into them, and the penalty for a small target is 18% where it was 45%. A man who changes target also has to spot the new one first.
- `tests/crouch.cpp` measures it on all twelve maps: from behind cover, crouching takes 58 hits a minute against 76 standing (it was 35 against 74), and 4% of the enemies you can see are blind to you (it was 16%). Build it like `tests/test.cpp` and run `crouch assets/old check`.
- **New icon and banner,** rendered from the PC version's soldiers.

## New in 3.1 (Original 3DS)

- **Circle Pad Pro.** Turn it on in the options. The second pad looks, ZL aims, ZR and the accessory's R shoot. `source/cpp.cpp` holds all of it: a small thread of its own speaks to the accessory over infrared (`ir:USER`), so a slow or missing pad never holds a frame up. Every message is checked before it is believed; five unanswered questions in a row count as gone, everything held is let go, and it looks again once a second.
- Settings, scores and multiplayer are the same as in 3.0.

## New in 3.0

Everything since 2.1. The steps between are kept below under the numbers they had on the way.

### The last step

- **Half the work for the same soldier.** Every man, rifle and map is stored in an order that lets the graphics chip reuse the corners it has just worked out: 1.1 per triangle for a soldier where it was 2.3. That paid for half as many triangles again on men further off, and for seeing them in full detail from further away.
- **What cannot be seen is not drawn.** Maps are cut into 144 pieces instead of 64, a man wholly behind a wall is skipped with his shadow, and walls and ground too far off to show their grain are drawn with one picture instead of two or three.
- **Twice the things lying about.** Small objects have a store of their own now, so there is room: guitars, bicycles, tea things, a card game, radios, boots on sticks, spent brass, and the uniforms and papers left behind at Saigon.
- **Video memory is worked the way PlayStation 2 games worked it.** The screen's buffers take about two of its six megabytes on an original console and used to be alone in there. Now every picture reports how much of the screen it paints, and the ones that paint most for their size live in video memory; when you take up another rifle or the enemy reaches the wall, pictures change places between two frames. Whatever gaps remain hold anything that fits, which gives the main memory back. That paid for rounder men, and for the soldiers the original console's squads used to go without.
- The original console also spends the time it has left over on more detail. Loading reads the card in larger pieces.
- The rifles on the lower screen have seen some use.
- **Maps always fit.** An original console keeps one place in memory for the ground, large enough for the largest map, so that going from a small one to a big one cannot fail however broken up the free memory is.
- Consoles only see games they can play: 3.0 and everything after it see each other, older versions do not.

## New in 2.5

- **The light of a PlayStation 2 war game.** Captures of World at War: Final Fronts, Call of Duty 3 and Halo were measured, and every texture, sky, light and map now goes through `era.py` on its way in: about half the colour, one tint to a map, pale skies, black shadows. It is baked in, so it costs the console nothing.
- **Less on the screen.** The compass and the ammunition fade away when they are not needed, captions have no box, and each fight opens on a black screen with the date typed out.
- **War damage** burnt into the ground of every map, splintered timber, roofing, burst sandbags, and the dead under ponchos. The dead bleed into the ground and lie there longer.
- **Mud, sweat and dirty faces** painted into every soldier.
- **Two sets of ground.** The first maps are all back, with solid objects in place of flat cards, and the jungle maps are separate: 29 January 1973, the first morning after the ceasefire. The campaign can be played on either.
- **Reloading takes the magazine out,** and the sandbag walls no longer flicker or show gaps.
- **The spare memory is spent.** The ground where the fighting is has its own two sheets at twice the sharpness, with stones, boot prints and leaves in it; rifles have four times the picture on an Original console and are uncompressed on a New one; skies are uncompressed on both.
- **Worn rifles.** Steel gleams a little, dark wood and plastic hardly at all.
- **Men who stand like men:** four resting poses that run into each other, hips and shoulders that move when they walk, rice tubes, leaves and grenades.
- **Things lying about:** radios, rucksacks, helmets, stretchers, cooking fires, ammunition boxes, graves, spirit houses, mine signs, washing lines. They stay in sight further away; if a console falls behind, the game draws them closer in again by itself.
- No bell when a man dies, no score at the end.

## New in 2.4

The places, this time, on both consoles.

- **Jungle.** Coconut and areca palms, canopy trees hung with creepers, bamboo, banana, fern and thicker grass, three to six times as many plants as before, and a wall of trees to the horizon. They sway, and they stop bullets.
- **Skies and light.** Towering cloud over Kestrel, a burning dawn over the Bird Dog, smoke over Saigon, a moonlit night at Sparrow. Harder sun, cooler shadows, clearer air, red laterite earth.
- **Lived-in positions.** Ammunition cans, crates, planks, drums and burst sandbags along the walls and in the open.
- **A proper compass,** with your squad on it in green and enemy gunfire in red, and a plate for ammunition and grenades.
- **Enemies no longer settle in one spot.** If an assault stalls, they get up and come round for you.
- The maps changed, so everybody in a wireless game needs 2.4.

## New in 2.3

A picture update, aimed at the best-looking shooters of the PlayStation 2's last years.

- **Original 3DS / 2DS: the New 3DS's surfaces.** Photographed walls, sandbags, planks, rock, ground and grass at four times the pixels, the same maps, soldiers with over twice the triangles, rifles with three to five times as many, and 2x edge smoothing.
- **Real shadows.** Every man near you throws his own moving shadow along the sun.
- **The rest of the war.** Smoke columns, artillery flashes with the sound arriving late, tracers, and Hueys crossing the horizon.
- **Fire and earth.** Layered explosions, dirt thrown up by every round, clods, lingering dust, spent brass spinning past, muzzle glow, smoke off the barrel, dust hanging in the light.
- **Light.** Sun glare, fires that glow, a moving shine on gun metal, and a contrast and colour pass over the whole picture (Options, "Film look").
- **Sleeves** have folds and dirt. **Names** only show near your crosshair.
- If a frame runs late, detail comes down first and edge smoothing after it, on both consoles. The first start of this version checks the graphics chip again.

## New in 2.2

- **Speed counter** (Options, both versions): frames a second, the lowest second of the last five, and the milliseconds spent on the game, on issuing the picture, and by the graphics chip. Green is on target.
- **New 3DS: Graphics, Quality or Fast.** Quality runs at 30 with everything on. Fast draws with the original console's art and aims for 60. It can be changed in the middle of a battle. Edge smoothing and 3D belong to Quality.
- **New 3DS Quality looks much better.** Walls, sandbags, planks, crates, ground, leaves and grass are photographs of the real thing, lit by their own bumps, with a finer grain up close. The rifles have two and a half times the triangles, soldiers about half as many again.
- **It finds its own limit.** While there is time to spare in a frame, Quality spends it on detail further away. If a frame runs late it gives some back, and edge smoothing after that.
- **Tidier teammates, both versions.** Scalp no longer shows through the backs of their heads, or foreheads through their hats.
- **New 3DS: a smaller file,** even with both sets of art in it.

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
The men beside you have their own texture sheet, about twice the detail of the enemy's, and more polygons. They are different men: a sergeant with a moustache and a cigarette, one bareheaded with a goatee, one with a light beard, army glasses and a boonie hat, and a fourth. In Saigon your men are Vietnamese.

## The ground
The first ground is below. **The War of the Flags** is the same three places as jungle on 29 January 1973, the first morning after the ceasefire: Kestrel, Bird Dog and the Palm Road, with ARVN soldiers beside you and the Viet Cong in front.

- **Kestrel Hill, 31 January 1968.** The first small base, moved to the top of its hill. Alone or with a squad of three; one of them always walks the wire.
- **Bird Dog Hill, 31 January 1968.** You, an M2 Carbine and your burning O-1. Hold ten waves and a helicopter comes. Then you may stay.
- **Saigon, 29 April 1975.** The last road in. Highway 1 from the north, a basic barricade across it, a ditch down each side, and the city burning on the horizon behind you. You and eight ARVN soldiers, or up to four players and four soldiers. Each attack is bigger than the last until it reaches **60 men on an Original 3DS or 90 on a New 3DS**. From then on the attacks stay that size and **nobody sends any more ammunition**: the crates are empty and nothing comes between attacks. The other guns by the barricade are your last reserve. There is no helicopter. (The city, the date and the shortage are real; this particular roadblock is invented.)

**Local wireless:** up to 4 players, no router needed. Original and New 3DS consoles can play together. Empty places on Kestrel and in Saigon are filled by soldiers. If anyone in a Saigon game is on an Original 3DS, the limit is 60 for everybody. Every console should run the same version. The campaign is played alone.

## How it fits
Core 0 runs the fight and the picture. Core 1 runs all sound mixing inside the 30% the system allows. At most 48 enemies are alive at once on the hills, 60 (Original) or 90 (New) in Saigon. Soldiers are the PC version's, shrink-wrapped to 2100 triangles (3450 on New 3DS) with two simpler versions for distance, and their movement is pre-recorded and blended by the GPU. Every wall, sandbag and crate shares one compressed texture atlas; light and shadow are ray-traced once, on a PC, and baked in. All enemies follow one shared path map. Everything off screen is skipped, and detail drops by itself if a frame runs late.

## Building
`./build.sh` needs devkitPro's `3ds-dev`, plus `makerom` (Project_CTR) and `bannertool` (set `MAKEROM` and `BANNERTOOL` if they are not on the path). The baked assets are in `assets/`. `bake/` is the PC tool that makes them from the PC version. `tests/test.cpp` checks the game code on a PC: `g++ -std=gnu++17 -O2 tests/test.cpp source/game.cpp -o t && ./t assets/old assets/new`.

Uses libctru, citro3d and tex3ds (devkitPro, zlib licence). The baker uses meshoptimizer and xatlas (MIT). People: MakeHuman, CC0.
