import json,subprocess,os,concurrent.futures as cf
def cu(u,f):
    if os.path.exists(f) and os.path.getsize(f)>500:return
    os.makedirs(os.path.dirname(f),exist_ok=True); subprocess.run(['curl','-sL','--retry','3','-m','90','-o',f,u])
T="withered_grass red_dirt_mud_01 dirt gravelly_sand gravel_floor rocky_trail farm_soil farm_furrows forest_ground_04 dirty_concrete concrete_layers worn_mossy_plasterwall hessian_230 weathered_brown_planks brown_planks_03 worn_planks green_rough_planks worn_corrugated_iron corrugated_iron_02 green_metal_rust red_brick_03 broken_brick_wall rough_plaster_broken damaged_plaster worn_plaster_wall clay_roof_tiles_02 clay_roof_tiles_03 bark_brown_02 palm_tree_bark reed_roof_03 bamboo_wall bamboo_wall_02 brown_leather rubber_tiles burned_ground_01 rusty_metal_04 rusty_metal_05 rust_coarse_01 old_stone_wall rustic_stone_wall coral_stone_wall rough_linen cotton_jersey denim_fabric_04 floor_tiles_08 patterned_brick_floor white_plaster_rough_01 white_stucco_02 yellow_plaster asphalt_02 worn_asphalt concrete_pavers_02 pavement_03 painted_metal_shutter worn_shutter roof_slates_03 leafy_grass grass_ground metal_plate_02 lacquered_cherry_wood concrete_wall_005 concrete_wall_003 smooth_concrete_floor ribbed_corduroy caban blue_metal_plate".split()
M="old_military_crate wooden_military_crate ammo_box Barrel_01 barrel_03 metal_jerrycan_green vintage_suitcase vintage_radio_transceiver old_tyre wooden_crate_01 covered_car exterior_aircon_unit trashbag wicker_basket_01 rock_07 rock_09 rusted_wheel_rim_01 cardboard_box_01 wooden_table_02 metal_office_desk medical_box old_bed_frame wooden_bucket_02 fern_02 shrub_02 potted_plant_04 street_lamp_02 utility_box_01 can_rusted vintage_oil_lamp Lantern_01 metal_trash_can wooden_barrels_01 painted_wooden_chair_01 gallinera_chair wooden_picnic_table cement_bag concrete_road_barrier stone_01 tree_stump_01 dry_branches_medium_01".split()
def info(i):
    f=f'info/{i}.json'; cu(f'https://api.polyhaven.com/files/{i}',f); return i,json.load(open(f))
with cf.ThreadPoolExecutor(12) as p:
    jobs=[]
    for i,d in p.map(info,T):
        for k in ('Diffuse','nor_gl','arm','Displacement'):
            if k in d and 'jpg' in d[k].get('1k',{}): jobs.append((d[k]['1k']['jpg']['url'],f'tx/{i}_{k}.jpg'))
            else: print('no',i,k,list(d)[:12])
    for i,d in p.map(info,M):
        g=d['gltf']['1k']['gltf']; jobs.append((g['url'],f'md/{i}/{i}.gltf'))
        for n,q in g['include'].items(): jobs.append((q['url'],f'md/{i}/{n}'))
    print(len(jobs)); list(p.map(lambda a:cu(*a),jobs))
