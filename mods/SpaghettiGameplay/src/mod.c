#include "modding.h"
#include "recompconfig.h"

#include <ultra64.h>
#include <common_structs.h>
#include <defines.h>
#include <course.h>
#include <vehicles.h>
#include <waypoints.h>
#include <actor_types.h>
#include <sounds.h>

typedef struct {
    s16 x;
    s16 z;
} Path2D;

extern s32 gModeSelection;
extern s32 gCCSelection;
extern s32 gPlayerCountSelection1;
extern u16 gNumActors;
extern Path2D* gVehicle2DWaypoint;
extern s32 gVehicle2DWaypointLength;
extern u16 isCrossingTriggeredByIndex[];
extern u16 sCrossingActiveTimer[];

s16 add_actor_to_empty_slot(Vec3f, Vec3s, Vec3f, s16);
s16 update_vehicle_following_waypoint(Vec3f, s16*, f32);
void initialize_toads_turnpike_vehicle(f32, f32, s32, s32, VehicleStuff*, TrackWaypoint*);
void update_vehicle_follow_waypoint(VehicleStuff*);
void func_80013F7C(s32, Player*, VehicleStuff*, f32, f32, s32, u32);
void func_800146B8(s32, s32, VehicleStuff*);
void set_vehicle_pos_waypoint(TrainCarStuff*, Path2D*, u16);
void sync_train_components(TrainCarStuff*, s16);

#define MAX_EXTRA_TOAD_VEHICLES 4
#define MAX_EXTRA_TRAINS 2
#define SAFE_FREE_ACTOR_RESERVE 12

static Player* sLastSpawnedPlayer;
static s32 sLastSpawnedPlayerType;

static VehicleStuff sExtraBoxTrucks[MAX_EXTRA_TOAD_VEHICLES];
static VehicleStuff sExtraSchoolBuses[MAX_EXTRA_TOAD_VEHICLES];
static VehicleStuff sExtraTankerTrucks[MAX_EXTRA_TOAD_VEHICLES];
static VehicleStuff sExtraCars[MAX_EXTRA_TOAD_VEHICLES];
static s32 sExtraBoxTruckCount;
static s32 sExtraSchoolBusCount;
static s32 sExtraTankerTruckCount;
static s32 sExtraCarCount;

static TrainStuff sExtraTrains[MAX_EXTRA_TRAINS];
static s32 sExtraTrainCount;
static s32 sExtraTrainSpawned[MAX_EXTRA_TRAINS];
static u16 sExtraCrossingTimers[2];

static s32 clamp_setting(const char* key, s32 maximum) {
    double value = recomp_get_config_double(key);
    if (value < 0.0) {
        value = 0.0;
    }
    if (value > (double)maximum) {
        value = (double)maximum;
    }
    return (s32)(value + 0.5);
}

static s32 count_free_actor_slots(void) {
    s32 count = 0;
    s32 i;
    for (i = 0; i < ACTOR_LIST_SIZE; i++) {
        if (gActorList[i].flags == 0) {
            count++;
        }
    }
    return count;
}

static s16 add_actor_safely(Vec3f position, Vec3s rotation, Vec3f velocity, s16 actorType) {
    if (gNumActors >= (ACTOR_LIST_SIZE - SAFE_FREE_ACTOR_RESERVE)) {
        return -1;
    }
    if (count_free_actor_slots() <= SAFE_FREE_ACTOR_RESERVE) {
        return -1;
    }
    return add_actor_to_empty_slot(position, rotation, velocity, actorType);
}

static void copy_vehicle(VehicleStuff* destination, const VehicleStuff* source) {
    s32 i;
    destination->unused = source->unused;
    for (i = 0; i < 3; i++) {
        destination->position[i] = source->position[i];
        destination->velocity[i] = source->velocity[i];
        destination->rotation[i] = source->rotation[i];
    }
    destination->waypointIndex = source->waypointIndex;
    destination->actorIndex = -1;
    destination->speed = source->speed;
    destination->someMultiplierTheSequel = source->someMultiplierTheSequel;
    destination->someType = source->someType;
    destination->someFlags = 0;
    destination->someFlagsTheSequel = 0;
}

static void initialize_extra_toad_vehicles(
    VehicleStuff* output,
    s32* outputCount,
    s32 requestedExtra,
    s32 pathOffset,
    s16 actorType
) {
    VehicleStuff temporary[NUM_RACE_CARS + MAX_EXTRA_TOAD_VEHICLES];
    s32 baseCount = NUM_RACE_CARS;
    s32 totalCount;
    s32 i;
    f32 speedA;
    f32 speedB;

    *outputCount = 0;
    if (requestedExtra <= 0 || gWaypointCountByPathIndex[0] == 0 || D_80164550[0] == 0) {
        return;
    }

    // Time Trials use a different fixed vehicle count. Keep this extension to
    // Grand Prix / Versus / Battle, where the original traffic arrays are stable.
    if (gModeSelection == TIME_TRIALS) {
        return;
    }

    totalCount = baseCount + requestedExtra;
    speedA = ((gCCSelection * 90.0f) / 216.0f) + 4.583333333333333f;
    speedB = ((gCCSelection * 90.0f) / 216.0f) + 2.9166666666666665f;

    initialize_toads_turnpike_vehicle(
        speedA,
        speedB,
        totalCount,
        pathOffset,
        temporary,
        D_80164550[0]
    );

    for (i = 0; i < requestedExtra; i++) {
        s16 actorIndex;
        copy_vehicle(&output[i], &temporary[baseCount + i]);
        actorIndex = add_actor_safely(
            output[i].position,
            output[i].rotation,
            output[i].velocity,
            actorType
        );
        if (actorIndex < 0) {
            output[i].actorIndex = -1;
            break;
        }
        output[i].actorIndex = actorIndex;
        (*outputCount)++;
    }
}

static void reset_toad_extras(void) {
    sExtraBoxTruckCount = 0;
    sExtraSchoolBusCount = 0;
    sExtraTankerTruckCount = 0;
    sExtraCarCount = 0;
}

static void spawn_toad_extras(void) {
    reset_toad_extras();
    if (gCurrentCourseId != COURSE_TOADS_TURNPIKE) {
        return;
    }

    initialize_extra_toad_vehicles(
        sExtraBoxTrucks,
        &sExtraBoxTruckCount,
        clamp_setting("turnpike_extra_trucks", MAX_EXTRA_TOAD_VEHICLES),
        0,
        ACTOR_BOX_TRUCK
    );
    initialize_extra_toad_vehicles(
        sExtraSchoolBuses,
        &sExtraSchoolBusCount,
        clamp_setting("turnpike_extra_buses", MAX_EXTRA_TOAD_VEHICLES),
        75,
        ACTOR_SCHOOL_BUS
    );
    initialize_extra_toad_vehicles(
        sExtraTankerTrucks,
        &sExtraTankerTruckCount,
        clamp_setting("turnpike_extra_tankers", MAX_EXTRA_TOAD_VEHICLES),
        50,
        ACTOR_TANKER_TRUCK
    );
    initialize_extra_toad_vehicles(
        sExtraCars,
        &sExtraCarCount,
        clamp_setting("turnpike_extra_cars", MAX_EXTRA_TOAD_VEHICLES),
        25,
        ACTOR_CAR
    );
}

static void update_extra_vehicle_list(VehicleStuff* vehicles, s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (vehicles[i].actorIndex >= 0) {
            update_vehicle_follow_waypoint(&vehicles[i]);
        }
    }
}

static void clear_train(TrainStuff* train) {
    s32 i;
    train->speed = 5.0f;
    train->someFlags = 0;
    train->numCars = 0;
    train->unused = 0;
    train->locomotive.actorIndex = -1;
    train->tender.actorIndex = -1;
    train->tender.isActive = 0;
    for (i = 0; i < NUM_PASSENGER_CAR_ENTRIES; i++) {
        train->passengerCars[i].actorIndex = -1;
        train->passengerCars[i].isActive = 0;
    }
}

static void set_train_rolling_stock(TrainStuff* train, s32 carriages, s32 tenderEnabled) {
    s32 i;
    if (gPlayerCountSelection1 == ONE_PLAYERS_SELECTED) {
        train->tender.isActive = tenderEnabled ? 1 : 0;
        for (i = 0; i < NUM_PASSENGER_CAR_ENTRIES; i++) {
            train->passengerCars[i].isActive = (i < carriages) ? 1 : 0;
        }
    } else if (
        gPlayerCountSelection1 == TWO_PLAYERS_SELECTED &&
        gModeSelection != GRAND_PRIX
    ) {
        // Preserve the original 2-player Versus/Battle train layout.
        train->tender.isActive = 1;
        train->passengerCars[NUM_PASSENGER_CAR_ENTRIES - 1].isActive = 1;
    } else {
        // Match the original reduced train in 2-player Grand Prix and 3/4-player modes.
        train->tender.isActive = 0;
        for (i = 0; i < NUM_PASSENGER_CAR_ENTRIES; i++) {
            train->passengerCars[i].isActive = 0;
        }
    }

    train->numCars = train->tender.isActive ? 1 : 0;
    for (i = 0; i < NUM_PASSENGER_CAR_ENTRIES; i++) {
        if (train->passengerCars[i].isActive == 1) {
            train->numCars++;
        }
    }
}

static void initialize_extra_trains(void) {
    s32 i;
    s32 j;
    s32 requested = clamp_setting("kalimari_extra_trains", MAX_EXTRA_TRAINS);
    s32 carriages = clamp_setting("kalimari_train_carriages", NUM_PASSENGER_CAR_ENTRIES);
    s32 tenderEnabled = clamp_setting("kalimari_train_tender", 1);
    s32 totalTrains = NUM_TRAINS + requested;

    sExtraTrainCount = 0;
    sExtraCrossingTimers[0] = 0;
    sExtraCrossingTimers[1] = 0;
    for (i = 0; i < MAX_EXTRA_TRAINS; i++) {
        clear_train(&sExtraTrains[i]);
        sExtraTrainSpawned[i] = 0;
    }

    if (gCurrentCourseId != COURSE_KALAMARI_DESERT ||
        gVehicle2DWaypoint == 0 ||
        gVehicle2DWaypointLength <= 0) {
        return;
    }

    // The original 1-player trains already have five passenger-car slots each.
    // Expose a slider for those trains without changing their storage layout.
    if (gPlayerCountSelection1 == ONE_PLAYERS_SELECTED) {
        for (i = 0; i < NUM_TRAINS; i++) {
            set_train_rolling_stock(&gTrainList[i], carriages, tenderEnabled);
        }
    }

    for (i = 0; i < requested; i++) {
        TrainStuff* train = &sExtraTrains[i];
        u16 waypointOffset = (u16)(
            (((i + NUM_TRAINS) * gVehicle2DWaypointLength) / totalTrains + 160) %
            gVehicle2DWaypointLength
        );

        clear_train(train);
        train->speed = 5.0f;

        for (j = 0; j < NUM_PASSENGER_CAR_ENTRIES; j++) {
            waypointOffset = (u16)((waypointOffset + 4) % gVehicle2DWaypointLength);
            set_vehicle_pos_waypoint(
                &train->passengerCars[j],
                &gVehicle2DWaypoint[waypointOffset],
                waypointOffset
            );
        }

        waypointOffset = (u16)((waypointOffset + 3) % gVehicle2DWaypointLength);
        set_vehicle_pos_waypoint(
            &train->tender,
            &gVehicle2DWaypoint[waypointOffset],
            waypointOffset
        );

        waypointOffset = (u16)((waypointOffset + 4) % gVehicle2DWaypointLength);
        set_vehicle_pos_waypoint(
            &train->locomotive,
            &gVehicle2DWaypoint[waypointOffset],
            waypointOffset
        );

        set_train_rolling_stock(train, carriages, tenderEnabled);
        sExtraTrainCount++;
    }
}

static s32 count_active_train_parts(const TrainStuff* train) {
    s32 count = 1; // locomotive
    s32 i;
    if (train->tender.isActive == 1) {
        count++;
    }
    for (i = 0; i < NUM_PASSENGER_CAR_ENTRIES; i++) {
        if (train->passengerCars[i].isActive == 1) {
            count++;
        }
    }
    return count;
}

static s16 spawn_train_part(TrainCarStuff* car, s16 actorType, f32 speed) {
    Vec3s rotation = { 0, 0, 0 };
    f32 oldX = car->position[0];
    f32 oldZ = car->position[2];
    s16 yaw = update_vehicle_following_waypoint(
        car->position,
        (s16*)&car->waypointIndex,
        speed
    );

    car->velocity[0] = car->position[0] - oldX;
    car->velocity[1] = 0.0f;
    car->velocity[2] = car->position[2] - oldZ;
    rotation[1] = yaw;
    car->actorIndex = add_actor_safely(
        car->position,
        rotation,
        car->velocity,
        actorType
    );
    return car->actorIndex;
}

static void spawn_extra_train_actors(void) {
    s32 i;
    s32 j;
    for (i = 0; i < sExtraTrainCount; i++) {
        TrainStuff* train = &sExtraTrains[i];
        s32 required = count_active_train_parts(train);
        s32 spawned = 0;

        if (count_free_actor_slots() <= (SAFE_FREE_ACTOR_RESERVE + required)) {
            continue;
        }

        if (spawn_train_part(&train->locomotive, ACTOR_TRAIN_ENGINE, train->speed) >= 0) {
            spawned++;
        }
        if (spawned == 0) {
            continue;
        }

        if (train->tender.isActive == 1) {
            if (spawn_train_part(&train->tender, ACTOR_TRAIN_TENDER, train->speed) >= 0) {
                spawned++;
            }
        }

        for (j = 0; j < NUM_PASSENGER_CAR_ENTRIES; j++) {
            if (train->passengerCars[j].isActive == 1) {
                if (spawn_train_part(
                    &train->passengerCars[j],
                    ACTOR_TRAIN_PASSENGER_CAR,
                    train->speed
                ) >= 0) {
                    spawned++;
                }
            }
        }

        sExtraTrainSpawned[i] = (spawned == required) ? 1 : 0;
    }
}

static void update_train_part(TrainCarStuff* car, f32 speed) {
    f32 oldX;
    f32 oldZ;
    s16 yaw;
    if (car->actorIndex < 0) {
        return;
    }
    oldX = car->position[0];
    oldZ = car->position[2];
    yaw = update_vehicle_following_waypoint(
        car->position,
        (s16*)&car->waypointIndex,
        speed
    );
    car->velocity[0] = car->position[0] - oldX;
    car->velocity[1] = 0.0f;
    car->velocity[2] = car->position[2] - oldZ;
    sync_train_components(car, yaw);
}

static void update_extra_trains(void) {
    s32 i;
    s32 j;
    for (i = 0; i < sExtraTrainCount; i++) {
        TrainStuff* train = &sExtraTrains[i];
        if (!sExtraTrainSpawned[i]) {
            continue;
        }
        update_train_part(&train->locomotive, train->speed);
        if (train->tender.isActive == 1) {
            update_train_part(&train->tender, train->speed);
        }
        for (j = 0; j < NUM_PASSENGER_CAR_ENTRIES; j++) {
            if (train->passengerCars[j].isActive == 1) {
                update_train_part(&train->passengerCars[j], train->speed);
            }
        }
    }
}

static s32 extra_train_crosses(s32 trainIndex, s32 crossingIndex) {
    TrainStuff* train;
    f32 completion;
    f32 crossing;
    if (trainIndex < 0 || trainIndex >= sExtraTrainCount || !sExtraTrainSpawned[trainIndex]) {
        return 0;
    }
    if (gVehicle2DWaypointLength <= 0) {
        return 0;
    }

    train = &sExtraTrains[trainIndex];
    completion = (f32)train->locomotive.waypointIndex / (f32)gVehicle2DWaypointLength;
    crossing = (crossingIndex == 0) ? 0.42299348f : 0.72017354f;
    return (completion > (crossing - 0.1f)) &&
           (completion < (((f32)train->numCars * 0.01f) + crossing + 0.01f));
}

static void update_extra_crossings(void) {
    s32 crossing;
    s32 train;
    for (crossing = 0; crossing < 2; crossing++) {
        s32 active = 0;
        for (train = 0; train < sExtraTrainCount; train++) {
            if (extra_train_crosses(train, crossing)) {
                active = 1;
                break;
            }
        }
        if (active) {
            if (sExtraCrossingTimers[crossing] < 0xFFFF) {
                sExtraCrossingTimers[crossing]++;
            }
            isCrossingTriggeredByIndex[crossing] = 1;
            if (sCrossingActiveTimer[crossing] < sExtraCrossingTimers[crossing]) {
                sCrossingActiveTimer[crossing] = sExtraCrossingTimers[crossing];
            }
        } else {
            sExtraCrossingTimers[crossing] = 0;
        }
    }
}

RECOMP_HOOK("spawn_player")
void spaghetti_gameplay_spawn_player_hook(
    Player* player,
    s8 playerIndex,
    f32 startingRow,
    f32 startingColumn,
    f32 arg4,
    f32 arg5,
    u16 characterId,
    s16 playerType
) {
    (void)playerIndex;
    (void)startingRow;
    (void)startingColumn;
    (void)arg4;
    (void)arg5;
    (void)characterId;
    sLastSpawnedPlayer = player;
    sLastSpawnedPlayerType = playerType;
}

RECOMP_HOOK_RETURN("spawn_player")
void spaghetti_gameplay_spawn_player_return_hook(void) {
    double multiplier = recomp_get_config_double("cpu_speed_multiplier");
    if (sLastSpawnedPlayer != 0 &&
        (sLastSpawnedPlayerType & PLAYER_KART_AI) != 0 &&
        (sLastSpawnedPlayerType & PLAYER_HUMAN) == 0 &&
        multiplier > 1.0) {
        if (multiplier > 1.5) {
            multiplier = 1.5;
        }
        sLastSpawnedPlayer->topSpeed = (f32)(sLastSpawnedPlayer->topSpeed * multiplier);
    }
    sLastSpawnedPlayer = 0;
    sLastSpawnedPlayerType = 0;
}

RECOMP_HOOK_RETURN("init_vehicles_trains")
void spaghetti_gameplay_init_trains_return_hook(void) {
    initialize_extra_trains();
}

RECOMP_HOOK_RETURN("spawn_course_vehicles")
void spaghetti_gameplay_spawn_course_vehicles_return_hook(void) {
    if (gCurrentCourseId == COURSE_TOADS_TURNPIKE) {
        spawn_toad_extras();
        sExtraTrainCount = 0;
        sExtraTrainSpawned[0] = 0;
        sExtraTrainSpawned[1] = 0;
    } else if (gCurrentCourseId == COURSE_KALAMARI_DESERT) {
        reset_toad_extras();
        spawn_extra_train_actors();
    } else {
        reset_toad_extras();
        sExtraTrainCount = 0;
        sExtraTrainSpawned[0] = 0;
        sExtraTrainSpawned[1] = 0;
    }
}

RECOMP_HOOK_RETURN("update_vehicle_box_trucks")
void spaghetti_gameplay_update_box_trucks_return_hook(void) {
    update_extra_vehicle_list(sExtraBoxTrucks, sExtraBoxTruckCount);
}

RECOMP_HOOK_RETURN("update_vehicle_school_bus")
void spaghetti_gameplay_update_school_buses_return_hook(void) {
    update_extra_vehicle_list(sExtraSchoolBuses, sExtraSchoolBusCount);
}

RECOMP_HOOK_RETURN("update_vehicle_tanker_trucks")
void spaghetti_gameplay_update_tankers_return_hook(void) {
    update_extra_vehicle_list(sExtraTankerTrucks, sExtraTankerTruckCount);
}

RECOMP_HOOK_RETURN("update_vehicle_cars")
void spaghetti_gameplay_update_cars_return_hook(void) {
    update_extra_vehicle_list(sExtraCars, sExtraCarCount);
}

RECOMP_HOOK_RETURN("update_vehicle_trains")
void spaghetti_gameplay_update_trains_return_hook(void) {
    update_extra_trains();
}

RECOMP_HOOK_RETURN("func_80013054")
void spaghetti_gameplay_train_crossing_return_hook(void) {
    if (gCurrentCourseId == COURSE_KALAMARI_DESERT) {
        update_extra_crossings();
    }
}

RECOMP_HOOK("func_800148C4")
void spaghetti_gameplay_box_truck_collision_hook(s32 playerId, Player* player) {
    if (sExtraBoxTruckCount > 0) {
        func_80013F7C(
            playerId, player, sExtraBoxTrucks, 55.0f, 12.5f, sExtraBoxTruckCount,
            SOUND_ARG_LOAD(0x51, 0x01, 0x80, 0x03)
        );
    }
}

RECOMP_HOOK("func_8001490C")
void spaghetti_gameplay_box_truck_ai_hook(s32 playerId) {
    if (sExtraBoxTruckCount > 0) {
        func_800146B8(playerId, sExtraBoxTruckCount, sExtraBoxTrucks);
    }
}

RECOMP_HOOK("func_80014A18")
void spaghetti_gameplay_school_bus_collision_hook(s32 playerId, Player* player) {
    if (sExtraSchoolBusCount > 0) {
        func_80013F7C(
            playerId, player, sExtraSchoolBuses, 70.0f, 12.5f, sExtraSchoolBusCount,
            SOUND_ARG_LOAD(0x51, 0x01, 0x80, 0x02)
        );
    }
}

RECOMP_HOOK("func_80014A60")
void spaghetti_gameplay_school_bus_ai_hook(s32 playerId) {
    if (sExtraSchoolBusCount > 0) {
        func_800146B8(playerId, sExtraSchoolBusCount, sExtraSchoolBuses);
    }
}

RECOMP_HOOK("func_80014B6C")
void spaghetti_gameplay_tanker_collision_hook(s32 playerId, Player* player) {
    if (sExtraTankerTruckCount > 0) {
        func_80013F7C(
            playerId, player, sExtraTankerTrucks, 55.0f, 12.5f, sExtraTankerTruckCount,
            SOUND_ARG_LOAD(0x51, 0x01, 0x80, 0x04)
        );
    }
}

RECOMP_HOOK("func_80014BB4")
void spaghetti_gameplay_tanker_ai_hook(s32 playerId) {
    if (sExtraTankerTruckCount > 0) {
        func_800146B8(playerId, sExtraTankerTruckCount, sExtraTankerTrucks);
    }
}

RECOMP_HOOK("func_80014CC0")
void spaghetti_gameplay_car_collision_hook(s32 playerId, Player* player) {
    if (sExtraCarCount > 0) {
        func_80013F7C(
            playerId, player, sExtraCars, 11.5f, 8.5f, sExtraCarCount,
            SOUND_ARG_LOAD(0x51, 0x01, 0x80, 0x05)
        );
    }
}

RECOMP_HOOK("func_80014D08")
void spaghetti_gameplay_car_ai_hook(s32 playerId) {
    if (sExtraCarCount > 0) {
        func_800146B8(playerId, sExtraCarCount, sExtraCars);
    }
}
