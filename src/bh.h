#ifndef BH_H
#define BH_H

#include <genesis.h>
#include <maths.h>
#include <memory.h>

#define VER_MAJ 1
#define VER_MIN 0
#define VER_MICRO 0

typedef enum Direction_e Direction;
typedef enum Team_e Team;
typedef enum BoardGeo_e BoardGeo;
typedef enum CritterAnim_e CritterAnim;
typedef enum CritterState_e CritterState;
typedef enum DroneState_e DroneState;
typedef enum BGAnim_e BGAnim;
typedef enum ChaingunState_e ChaingunState;
typedef enum TurretState_e TurretState;
typedef enum RoundType_e RoundType;

typedef struct SearchResult_s SearchResult;
typedef struct SFX_s SFX;
typedef struct Board_s Board;
typedef struct Physics_s Physics;
typedef struct Bullet_s Bullet;
typedef struct Hittable_s Hittable;
typedef struct Block_s Block;
typedef struct Chaingun_s Chaingun;
typedef struct Critter_s Critter;
typedef struct PlayerChar_s PlayerChar;
typedef struct Drone_s Drone;
typedef struct Sprinkler_s Sprinkler;
typedef struct Player_s Player;
typedef struct Spawner_s Spawner;
typedef struct BG_s BG;
typedef struct Round_s Round;
typedef struct PhysicsQueueRequest_s PhysicsQueueRequest;
typedef struct Jukebox_s Jukebox;
typedef struct Turret_s Turret;
typedef struct BossHead_s BossHead;
typedef struct Menu_s Menu;
typedef struct Menu_Item_s Menu_Item;

// returns TRUE iff no further processing is needed
typedef bool (*PhysicsUpdate)(Physics *p);
typedef void (*PhysicsDel)(Physics *p);
// returns TRUE iff no further processing is needed
typedef bool (*OnHit)(Hittable *h, Bullet *other);
typedef void (*OnCollide)(Hittable *h, Hittable *other);
typedef void (*HittableCallback)(Hittable *h);
typedef int (*Menu_Select_CB)(Menu_Item *);


#include "resources.h"

#include "sqrt.h"
#include "utils.h"

#include "sfx.h"
#include "tiles.h"
#include "teams.h"
#include "board.h"
#include "search.h"
#include "physics.h"
#include "bullet.h"
#include "hittable.h"
#include "block.h"
#include "critter.h"
#include "player_char.h"
#include "drone.h"
#include "sprinkler.h"
#include "player.h"
#include "spawner.h"
#include "bg.h"
#include "round.h"
#include "physics_queue.h"
#include "jukebox.h"
#include "chaingun.h"
#include "turret.h"
#include "boss_head.h"
#include "save.h"
#include "menu.h"

#endif
