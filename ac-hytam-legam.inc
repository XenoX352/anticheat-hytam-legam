#if defined _ANTICHEAT_HYTAM_LEGAM_INC
    #endinput
#endif
#define _ANTICHEAT_HYTAM_LEGAM_INC

#include <open.mp>
#include <PawnPlus>
#include <YSI_Coding\y_hooks>
#include <YSI_Coding\y_commands>
#include <pawn-requests>
#include <Pawn.RakNet>
#include <vehicle-streamer>
#include <pp-dialog-pages>

#define AC_MAX_HEALTH            100.0
#define AC_MAX_ARMOUR            100.0
#define AC_MAX_VEHICLE_HEALTH    1000.0
#define AC_MAX_WEAPON_ID         46
#define AC_MAX_MONEY             999999999
#define AC_MAX_PING              500
#define AC_MAX_PACKET_LOSS       2.0
#define AC_MAX_WARNINGS          5
#define AC_SPRINT_SPEED          45.0
#define AC_VEHICLE_SPEED         300.0
#define AC_SWIM_SPEED            15.0
#define AC_AIRBREAK_THRESHOLD    0.5
#define AC_CHAT_INTERVAL         1000
#define AC_CHAT_MAX_MSGS         5
#define AC_AIMLOCK_DISTANCE      150.0
#define AC_AIMLOCK_ANGLE         10.0
#define AC_NOPS_THRESHOLD        50
#define AC_MAX_PLAYER_OBJECTS    2000
#define AC_WEBHOOK_URL           "https://discord.com/api/webhooks/your_webhook_id"
#define AC_DIALOG_ITEMS_PER_PAGE 15

#define DIALOG_AC_SETTINGS       13000

enum {
    AC_CHECK_SPEEDHACK,
    AC_CHECK_TELEPORT,
    AC_CHECK_WEAPONHACK,
    AC_CHECK_AMMOHACK,
    AC_CHECK_HEALTHHACK,
    AC_CHECK_GODMODE,
    AC_CHECK_AIMLOCK,
    AC_CHECK_NOPS,
    AC_CHECK_CRASH,
    AC_CHECK_AIRBREAK_ONFOOT,
    AC_CHECK_AIRBREAK_VEHICLE,
    AC_CHECK_CHATSPAM,
    AC_CHECK_VEHDAMAGE,
    AC_CHECK_CJRUN,
    AC_CHECK_RAPIDFIRE,
    AC_CHECK_OBJECTSPAM,
    AC_CHECK_INVISIBLE,
    AC_CHECK_FAKEKILL,
    AC_CHECK_FAKESPAWN,
    AC_CHECK_SYNCDATA,
    AC_CHECK_MOONLOADER,
    AC_CHECK_MONETLOADER,
    AC_CHECK_WALLHACK,
    AC_CHECK_PICKUPHACK,
    AC_CHECK_TUNINGHACK,
    AC_CHECK_PICKUPCRASH,
    AC_CHECK_VEHICLEMODCRASH,
    AC_CHECK_DRIVEBYCRASH,
    AC_CHECK_INVALID_PACKET,
    AC_CHECK_COUNT
};

new bool:g_acCheckEnabled[AC_CHECK_COUNT] = {
    true, true, true, true, true,
    true, true, true, true, true,
    true, true, true, true, true,
    true, true, true, true, true,
    true, true, true, true, true,
    true, true, true, true
};

static const g_acCheckNames[AC_CHECK_COUNT][] = {
    "Speed Hack",
    "Teleport Hack",
    "Weapon Hack",
    "Ammo Hack",
    "Health Hack",
    "God Mode",
    "Aim Lock",
    "Packet Flood (NoPS)",
    "Crash Attempt",
    "Airbreak (Onfoot)",
    "Airbreak (Vehicle)",
    "Chat Spam",
    "Vehicle Damage Hack",
    "CJ Run",
    "Rapid Fire",
    "Mapping Stealer (Object Spam)",
    "Invisibility",
    "Fake Kill",
    "Fake Spawn",
    "Sync Data Hack",
    "Moonloader",
    "Monetloader",
    "Wallhack",
    "Pickup Hack",
    "Tuning Hack",
    "Pickup Crash",
    "Vehicle Mod Crash",
    "Drive-by Crash",
    "Invalid Packet"
};

enum E_AC_DATA {
    bool:acEnabled,
    Float:acPos[3],
    Float:acLastHP,
    Float:acLastAP,
    Float:acLastVehHP,
    acLastMoney,
    acLastPing,
    acLastWeapon,
    acLastAmmo[47],
    acLastTick,
    acLastShotTick,
    acLastSpawnTick,
    acLastChatTime,
    acChatCount,
    acLastAnim,
    acLastSpecialAction,
    acWarnings,
    acFlags,
    bool:acSpawned,
    acShotCount,
    acHitCount,
    Float:acLastAimX,
    Float:acLastAimY,
    Float:acLastAimZ,
    acLastHitID,
    acLastHitTick,
    acLastShotWeapon,
    acLastShotTickPrecise,
    acLastPlayerObjectCount,
    acPickupTick,
    acCarModTick
}
static g_acData[MAX_PLAYERS][E_AC_DATA];

forward AC_OnCheatDetected(playerid, cheatcode, const details[]);
forward AC_OnCheatAction(playerid, cheatcode, action);

static stock Float:GetDistanceBetweenPoints(Float:x1, Float:y1, Float:z1, Float:x2, Float:y2, Float:z2) {
    new Float:dx = x2 - x1, Float:dy = y2 - y1, Float:dz = z2 - z1;
    return floatsqroot(dx*dx + dy*dy + dz*dz);
}

static stock bool:IsWeaponValid(weaponid) {
    return (0 <= weaponid <= 18) || (22 <= weaponid <= 46);
}

static stock GetWeaponSlot(weaponid) {
    if (weaponid == 0) return 0;
    if (1 <= weaponid <= 9) return 1;
    if (22 <= weaponid <= 24) return 2;
    if (25 <= weaponid <= 27) return 3;
    if (28 <= weaponid <= 32) return 4;
    if (33 <= weaponid <= 34) return 5;
    if (35 <= weaponid <= 36) return 6;
    if (37 <= weaponid <= 39) return 7;
    if (16 <= weaponid <= 18) return 8;
    if (40 <= weaponid <= 46) return 9;
    return 0;
}

static stock AC_ResetPlayerVars(playerid) {
    g_acData[playerid][acEnabled] = true;
    g_acData[playerid][acFlags] = 0;
    g_acData[playerid][acWarnings] = 0;
    g_acData[playerid][acChatCount] = 0;
    g_acData[playerid][acLastChatTime] = 0;
    g_acData[playerid][acShotCount] = 0;
    g_acData[playerid][acHitCount] = 0;
    g_acData[playerid][acLastPlayerObjectCount] = 0;
    g_acData[playerid][acPickupTick] = 0;
    g_acData[playerid][acCarModTick] = 0;
    GetPlayerPos(playerid, g_acData[playerid][acPos][0], g_acData[playerid][acPos][1], g_acData[playerid][acPos][2]);
    GetPlayerHealth(playerid, g_acData[playerid][acLastHP]);
    GetPlayerArmour(playerid, g_acData[playerid][acLastAP]);
    g_acData[playerid][acLastMoney] = GetPlayerMoney(playerid);
    g_acData[playerid][acLastPing] = GetPlayerPing(playerid);
    g_acData[playerid][acLastWeapon] = GetPlayerWeapon(playerid);
    for (new i; i < 47; i++) {
        g_acData[playerid][acLastAmmo][i] = 0;
    }
    new vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid) {
        new Float:hp;
        GetVehicleHealth(vehicleid, hp);
        g_acData[playerid][acLastVehHP] = hp;
    } else {
        g_acData[playerid][acLastVehHP] = 1000.0;
    }
    g_acData[playerid][acLastTick] = GetTickCount();
    g_acData[playerid][acLastShotTick] = GetTickCount();
    g_acData[playerid][acLastSpawnTick] = GetTickCount();
    g_acData[playerid][acLastAnim] = GetPlayerAnimationIndex(playerid);
    g_acData[playerid][acLastSpecialAction] = GetPlayerSpecialAction(playerid);
    g_acData[playerid][acSpawned] = false;
    g_acData[playerid][acLastAimX] = 0.0;
    g_acData[playerid][acLastAimY] = 0.0;
    g_acData[playerid][acLastAimZ] = 0.0;
    g_acData[playerid][acLastHitID] = INVALID_PLAYER_ID;
    g_acData[playerid][acLastHitTick] = 0;
    g_acData[playerid][acLastShotWeapon] = 0;
    g_acData[playerid][acLastShotTickPrecise] = 0;
    return 1;
}

hook OnPlayerConnect(playerid) {
    AC_ResetPlayerVars(playerid);
    if (g_acCheckEnabled[AC_CHECK_MOONLOADER] || g_acCheckEnabled[AC_CHECK_MONETLOADER]) {
        new version[32];
        GetPlayerVersion(playerid, version, sizeof(version));
        if (g_acCheckEnabled[AC_CHECK_MOONLOADER] && strfind(version, "moonloader", true) != -1) {
            AC_OnCheatDetected(playerid, AC_CHECK_MOONLOADER, "Moonloader detected");
            SetTimerEx("KickPlayerDelayed", 200, false, "i", playerid);
        }
        if (g_acCheckEnabled[AC_CHECK_MONETLOADER] && strfind(version, "monetloader", true) != -1) {
            AC_OnCheatDetected(playerid, AC_CHECK_MONETLOADER, "Monetloader detected");
            SetTimerEx("KickPlayerDelayed", 200, false, "i", playerid);
        }
    }
    return 1;
}

forward KickPlayerDelayed(playerid);
public KickPlayerDelayed(playerid) {
    Kick(playerid);
}

hook OnPlayerSpawn(playerid) {
    g_acData[playerid][acSpawned] = true;
    g_acData[playerid][acLastSpawnTick] = GetTickCount();
    AC_ResetPlayerVars(playerid);
    return 1;
}

hook OnPlayerUpdate(playerid) {
    if (!g_acData[playerid][acEnabled]) return 1;

    new tick = GetTickCount();
    new timediff = tick - g_acData[playerid][acLastTick];
    if (timediff < 1) return 1;

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);

    if (g_acCheckEnabled[AC_CHECK_SPEEDHACK] || g_acCheckEnabled[AC_CHECK_TELEPORT] || g_acCheckEnabled[AC_CHECK_CJRUN]) {
        new Float:speed = GetDistanceBetweenPoints(x, y, z, g_acData[playerid][acPos][0], g_acData[playerid][acPos][1], g_acData[playerid][acPos][2]);
        new Float:dist = speed;
        speed = speed * 1000.0 / float(timediff);

        if (g_acCheckEnabled[AC_CHECK_TELEPORT] && dist > 200.0 && timediff < 1000 && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) {
            AC_OnCheatDetected(playerid, AC_CHECK_TELEPORT, "Teleport detected");
        }

        new Float:maxSpeed = AC_SPRINT_SPEED;
        if (GetPlayerState(playerid) == PLAYER_STATE_DRIVER) {
            maxSpeed = AC_VEHICLE_SPEED;
            new veh = GetPlayerVehicleID(playerid);
            new Float:vh;
            GetVehicleHealth(veh, vh);
            if (g_acCheckEnabled[AC_CHECK_SPEEDHACK] && vh > g_acData[playerid][acLastVehHP] + 100.0 && g_acData[playerid][acLastVehHP] > 0.0) {
                AC_OnCheatDetected(playerid, AC_CHECK_HEALTHHACK, "Vehicle health increased abnormally");
                SetVehicleHealth(veh, g_acData[playerid][acLastVehHP]);
            }
            g_acData[playerid][acLastVehHP] = vh;
        }

        if (g_acCheckEnabled[AC_CHECK_CJRUN] && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) {
            new animidx = GetPlayerAnimationIndex(playerid);
            new sa = GetPlayerSpecialAction(playerid);
            if ((animidx == 1231 || animidx == 1226) && speed > 45.0 && sa != SPECIAL_ACTION_USEJETPACK) {
                AC_OnCheatDetected(playerid, AC_CHECK_CJRUN, "CJ Run detected");
            }
        }

        if (g_acCheckEnabled[AC_CHECK_SPEEDHACK] && speed > maxSpeed && !IsPlayerInWater(playerid) && GetPlayerSpecialAction(playerid) != SPECIAL_ACTION_USEJETPACK) {
            AC_OnCheatDetected(playerid, AC_CHECK_SPEEDHACK, "Speed hack");
        }
    }

    if (g_acCheckEnabled[AC_CHECK_SYNCDATA]) {
        new animidx = GetPlayerAnimationIndex(playerid);
        new sa = GetPlayerSpecialAction(playerid);
        if (animidx != g_acData[playerid][acLastAnim] && (animidx == 958 || animidx == 959 || animidx == 960)) {
            AC_OnCheatDetected(playerid, AC_CHECK_SYNCDATA, "Invalid animation change");
        }
        g_acData[playerid][acLastAnim] = animidx;
        g_acData[playerid][acLastSpecialAction] = sa;
    }

    if (g_acCheckEnabled[AC_CHECK_MONEYHACK]) {
        new money = GetPlayerMoney(playerid);
        if (money > g_acData[playerid][acLastMoney] + 1000000) {
            AC_OnCheatDetected(playerid, AC_CHECK_MONEYHACK, "Money hack");
            ResetPlayerMoney(playerid);
            GivePlayerMoney(playerid, g_acData[playerid][acLastMoney]);
        }
        g_acData[playerid][acLastMoney] = money;
    }

    if (g_acCheckEnabled[AC_CHECK_PING]) {
        new ping = GetPlayerPing(playerid);
        if (ping > AC_MAX_PING) {
            AC_OnCheatDetected(playerid, AC_CHECK_PING, "High ping");
            Kick(playerid);
        }
        g_acData[playerid][acLastPing] = ping;
    }

    if (g_acCheckEnabled[AC_CHECK_WEAPONHACK] || g_acCheckEnabled[AC_CHECK_AMMOHACK]) {
        for (new slot = 0; slot < 13; slot++) {
            new wep, ammo;
            GetPlayerWeaponData(playerid, slot, wep, ammo);
            if (g_acCheckEnabled[AC_CHECK_WEAPONHACK] && !IsWeaponValid(wep)) {
                AC_OnCheatDetected(playerid, AC_CHECK_WEAPONHACK, "Invalid weapon");
                ResetPlayerWeapons(playerid);
                break;
            }
            if (g_acCheckEnabled[AC_CHECK_AMMOHACK] && ammo > 9999 && wep != 38) {
                AC_OnCheatDetected(playerid, AC_CHECK_AMMOHACK, "Ammo hack");
                ResetPlayerWeapons(playerid);
                break;
            }
        }
    }

    if (g_acCheckEnabled[AC_CHECK_OBJECTSPAM]) {
        new objectCount = GetPlayerObjectCount(playerid);
        if (objectCount > AC_MAX_PLAYER_OBJECTS && objectCount > g_acData[playerid][acLastPlayerObjectCount] + 200) {
            AC_OnCheatDetected(playerid, AC_CHECK_OBJECTSPAM, "Mapping stealer (too many objects)");
        }
        g_acData[playerid][acLastPlayerObjectCount] = objectCount;
    }

    if (g_acCheckEnabled[AC_CHECK_INVISIBLE]) {
        if (GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_NONE && GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(playerid)) {
            AC_OnCheatDetected(playerid, AC_CHECK_INVISIBLE, "Invisible player");
        }
    }

    g_acData[playerid][acPos][0] = x;
    g_acData[playerid][acPos][1] = y;
    g_acData[playerid][acPos][2] = z;
    g_acData[playerid][acLastTick] = tick;
    return 1;
}

hook OnPlayerTakeDamage(playerid, issuerid, Float:amount, weaponid, bodypart) {
    if (!g_acData[playerid][acEnabled]) return 1;
    if (amount <= 0.0) return 1;

    new Float:hp;
    GetPlayerHealth(playerid, hp);

    if (g_acCheckEnabled[AC_CHECK_HEALTHHACK] && hp > g_acData[playerid][acLastHP] + 50.0) {
        AC_OnCheatDetected(playerid, AC_CHECK_HEALTHHACK, "Health hack (take damage)");
    }
    if (g_acCheckEnabled[AC_CHECK_GODMODE] && hp > AC_MAX_HEALTH && weaponid != 0) {
        AC_OnCheatDetected(playerid, AC_CHECK_GODMODE, "Godmode detected");
    }
    g_acData[playerid][acLastHP] = hp - amount;
    if (g_acCheckEnabled[AC_CHECK_GODMODE]) {
        SetTimerEx("_AC_CheckGodmode", 200, false, "i", playerid);
    }
    return 1;
}

forward _AC_CheckGodmode(playerid);
public _AC_CheckGodmode(playerid) {
    new Float:hp;
    GetPlayerHealth(playerid, hp);
    if (hp >= g_acData[playerid][acLastHP] && g_acData[playerid][acLastHP] < 100.0) {
        AC_OnCheatDetected(playerid, AC_CHECK_GODMODE, "Godmode (no health reduction)");
    }
}

hook OnPlayerWeaponShot(playerid, weaponid, hittype, hitid, Float:fX, Float:fY, Float:fZ) {
    if (!g_acData[playerid][acEnabled]) return 1;

    new tick = GetTickCount();
    g_acData[playerid][acShotCount]++;

    if (g_acCheckEnabled[AC_CHECK_RAPIDFIRE]) {
        if (weaponid == g_acData[playerid][acLastShotWeapon] && tick - g_acData[playerid][acLastShotTickPrecise] < 100) {
            new expectedInterval;
            switch (weaponid) {
                case 22, 23, 24: expectedInterval = 200;
                case 25, 27: expectedInterval = 1000;
                case 28, 29, 32: expectedInterval = 90;
                case 30, 31: expectedInterval = 110;
                case 33, 34: expectedInterval = 1000;
                case 35: expectedInterval = 1200;
                case 36: expectedInterval = 800;
                default: expectedInterval = 300;
            }
            if (tick - g_acData[playerid][acLastShotTickPrecise] < expectedInterval) {
                AC_OnCheatDetected(playerid, AC_CHECK_RAPIDFIRE, "Rapid fire");
            }
        }
        g_acData[playerid][acLastShotWeapon] = weaponid;
        g_acData[playerid][acLastShotTickPrecise] = tick;
    }

    if (g_acCheckEnabled[AC_CHECK_AIMLOCK] && hittype == BULLET_HIT_TYPE_PLAYER) {
        g_acData[playerid][acHitCount]++;
        if (hitid != g_acData[playerid][acLastHitID] && tick - g_acData[playerid][acLastHitTick] < 150) {
            g_acData[playerid][acLastHitTick] = tick;
            new Float:px, Float:py, Float:pz;
            GetPlayerPos(playerid, px, py, pz);
            new Float:tx, Float:ty, Float:tz;
            GetPlayerPos(hitid, tx, ty, tz);
            new Float:dist = GetDistanceBetweenPoints(px, py, pz, tx, ty, tz);
            if (dist > AC_AIMLOCK_DISTANCE) {
                AC_OnCheatDetected(playerid, AC_CHECK_AIMLOCK, "Aimlock (distance snap)");
            } else {
                new Float:angle = atan2(tz - pz, floatsqroot((tx-px)*(tx-px) + (ty-py)*(ty-py))) - atan2(fZ, floatsqroot(fX*fX + fY*fY));
                if (angle < 0.0) angle = -angle;
                if (angle > AC_AIMLOCK_ANGLE) {
                    AC_OnCheatDetected(playerid, AC_CHECK_AIMLOCK, "Aimlock (angle snap)");
                }
            }
        }
        g_acData[playerid][acLastHitID] = hitid;
        g_acData[playerid][acLastHitTick] = tick;
    }
    return 1;
}

hook OnPlayerText(playerid, text[]) {
    if (!g_acData[playerid][acEnabled] || !g_acCheckEnabled[AC_CHECK_CHATSPAM]) return 1;
    new tick = GetTickCount();
    if (tick - g_acData[playerid][acLastChatTime] < AC_CHAT_INTERVAL) {
        g_acData[playerid][acChatCount]++;
        if (g_acData[playerid][acChatCount] > AC_CHAT_MAX_MSGS) {
            AC_OnCheatDetected(playerid, AC_CHECK_CHATSPAM, "Chat spam");
            return 0;
        }
    } else {
        g_acData[playerid][acChatCount] = 1;
    }
    g_acData[playerid][acLastChatTime] = tick;
    return 1;
}

hook OnVehicleDamageStatusUpdate(vehicleid, playerid) {
    if (playerid == INVALID_PLAYER_ID || !g_acCheckEnabled[AC_CHECK_VEHDAMAGE]) return 1;
    if (!g_acData[playerid][acEnabled]) return 1;

    new Float:hp;
    GetVehicleHealth(vehicleid, hp);
    new panels, doors, lights, tires;
    GetVehicleDamageStatus(vehicleid, panels, doors, lights, tires);

    if (hp < g_acData[playerid][acLastVehHP] - 250.0 && g_acData[playerid][acLastVehHP] > 0.0) {
        new bool:collisionDetected = false;
        new Float:px, Float:py, Float:pz;
        GetPlayerPos(playerid, px, py, pz);
        for (new i = 0; i < MAX_VEHICLES; i++) {
            if (i != vehicleid && IsValidVehicle(i)) {
                new Float:vx, Float:vy, Float:vz;
                GetVehiclePos(i, vx, vy, vz);
                if (GetDistanceBetweenPoints(px, py, pz, vx, vy, vz) < 10.0) {
                    collisionDetected = true;
                    break;
                }
            }
        }
        if (!collisionDetected) {
            AC_OnCheatDetected(playerid, AC_CHECK_VEHDAMAGE, "Vehicle damage without collision (/mcar)");
            SetVehicleHealth(vehicleid, g_acData[playerid][acLastVehHP]);
        }
    }
    g_acData[playerid][acLastVehHP] = hp;
    return 1;
}

hook OnPlayerDeath(playerid, killerid, reason) {
    if (!g_acData[playerid][acEnabled]) return 1;
    if (g_acCheckEnabled[AC_CHECK_FAKEKILL] && killerid != INVALID_PLAYER_ID) {
        new Float:px, Float:py, Float:pz, Float:kx, Float:ky, Float:kz;
        GetPlayerPos(playerid, px, py, pz);
        GetPlayerPos(killerid, kx, ky, kz);
        new Float:dist = GetDistanceBetweenPoints(px, py, pz, kx, ky, kz);
        new wep = GetPlayerWeapon(killerid);
        if (dist > 150.0 && wep != 34 && wep != 33 && wep != 35) {
            AC_OnCheatDetected(killerid, AC_CHECK_FAKEKILL, "Fake kill");
        }
    }
    if (g_acCheckEnabled[AC_CHECK_FAKESPAWN] && !g_acData[playerid][acSpawned]) {
        AC_OnCheatDetected(playerid, AC_CHECK_FAKESPAWN, "Death without valid spawn");
    }
    return 1;
}

IPacket:AC_PACKET_AIM_SYNC(playerid, BitStream:bs) {
    if (!g_acData[playerid][acEnabled]) return 1;
    new Float:cX, Float:cY, Float:cZ, Float:fX, Float:fY, Float:fZ;
    BS_ReadFloat(bs, cX);
    BS_ReadFloat(bs, cY);
    BS_ReadFloat(bs, cZ);
    BS_ReadFloat(bs, fX);
    BS_ReadFloat(bs, fY);
    BS_ReadFloat(bs, fZ);
    g_acData[playerid][acLastAimX] = fX;
    g_acData[playerid][acLastAimY] = fY;
    g_acData[playerid][acLastAimZ] = fZ;
    return 1;
}

IPacket:AC_PACKET_VEHICLE_SYNC(playerid, BitStream:bs) {
    if (!g_acData[playerid][acEnabled] || !g_acCheckEnabled[AC_CHECK_AIRBREAK_VEHICLE]) return 1;
    new Float:quat[4], Float:pos[3], Float:velocity[3];
    BS_ReadFloat(bs, quat[0]); BS_ReadFloat(bs, quat[1]); BS_ReadFloat(bs, quat[2]); BS_ReadFloat(bs, quat[3]);
    BS_ReadFloat(bs, pos[0]); BS_ReadFloat(bs, pos[1]); BS_ReadFloat(bs, pos[2]);
    BS_ReadFloat(bs, velocity[0]); BS_ReadFloat(bs, velocity[1]); BS_ReadFloat(bs, velocity[2]);

    new tick = GetTickCount();
    new timediff = tick - g_acData[playerid][acLastTick];
    if (timediff > 0) {
        new Float:speed = floatsqroot(velocity[0]*velocity[0] + velocity[1]*velocity[1] + velocity[2]*velocity[2]);
        if (speed > 5.0 && pos[2] > g_acData[playerid][acPos][2] + 5.0) {
            new anim = GetPlayerAnimationIndex(playerid);
            if (anim != 1193 && anim != 1192) {
                AC_OnCheatDetected(playerid, AC_CHECK_AIRBREAK_VEHICLE, "Airbreak (vehicle)");
            }
        }
    }
    return 1;
}

IPacket:AC_PACKET_PLAYER_SYNC(playerid, BitStream:bs) {
    if (!g_acData[playerid][acEnabled] || !g_acCheckEnabled[AC_CHECK_AIRBREAK_ONFOOT]) return 1;
    new Float:quat[4], Float:pos[3], Float:velocity[3];
    BS_ReadFloat(bs, quat[0]); BS_ReadFloat(bs, quat[1]); BS_ReadFloat(bs, quat[2]); BS_ReadFloat(bs, quat[3]);
    BS_ReadFloat(bs, pos[0]); BS_ReadFloat(bs, pos[1]); BS_ReadFloat(bs, pos[2]);
    BS_ReadFloat(bs, velocity[0]); BS_ReadFloat(bs, velocity[1]); BS_ReadFloat(bs, velocity[2]);

    new tick = GetTickCount();
    new timediff = tick - g_acData[playerid][acLastTick];
    if (timediff > 0) {
        new Float:speed = floatsqroot(velocity[0]*velocity[0] + velocity[1]*velocity[1] + velocity[2]*velocity[2]);
        if (speed > 5.0 && pos[2] > g_acData[playerid][acPos][2] + 5.0 && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) {
            new anim = GetPlayerAnimationIndex(playerid);
            if (anim != 1130 && anim != 1131 && !IsPlayerInWater(playerid)) {
                AC_OnCheatDetected(playerid, AC_CHECK_AIRBREAK_ONFOOT, "Airbreak (onfoot)");
            }
        }
    }
    return 1;
}

IPacket:AC_PACKET_RPC(playerid, BitStream:bs) {
    if (!g_acData[playerid][acEnabled]) return 1;

    new rpcid;
    BS_ReadUint8(bs, rpcid);

    if (g_acCheckEnabled[AC_CHECK_CRASH] && rpcid == 71) {
        new vehicleid;
        BS_ReadUint16(bs, vehicleid);
        if (!IsValidVehicle(vehicleid)) {
            AC_OnCheatDetected(playerid, AC_CHECK_CRASH, "Crash attempt (invalid vehicle)");
            return 0;
        }
    }

    if (g_acCheckEnabled[AC_CHECK_PICKUPCRASH] && rpcid == 95) {
        new pickupid;
        BS_ReadUint16(bs, pickupid);
        if (pickupid < 0 || pickupid >= MAX_PICKUPS) {
            AC_OnCheatDetected(playerid, AC_CHECK_PICKUPCRASH, "Invalid pickup ID");
            return 0;
        }
    }

    if (g_acCheckEnabled[AC_CHECK_VEHICLEMODCRASH] && rpcid == 73) {
        new vehicleid, componentid;
        BS_ReadUint16(bs, vehicleid);
        BS_ReadUint16(bs, componentid);
        if (componentid < 1000 || componentid > 1193) {
            AC_OnCheatDetected(playerid, AC_CHECK_VEHICLEMODCRASH, "Invalid vehicle component");
            return 0;
        }
    }

    if (g_acCheckEnabled[AC_CHECK_DRIVEBYCRASH] && rpcid == 22) {
        new vehicleid;
        BS_ReadUint16(bs, vehicleid);
        if (!IsValidVehicle(vehicleid)) {
            AC_OnCheatDetected(playerid, AC_CHECK_DRIVEBYCRASH, "Drive-by on invalid vehicle");
            return 0;
        }
    }

    return 1;
}

IPacket:AC_INCOMING_PACKET(playerid, packetid, BitStream:bs) {
    if (!g_acData[playerid][acEnabled]) return 1;

    if (g_acCheckEnabled[AC_CHECK_NOPS]) {
        static ac_packetCount[MAX_PLAYERS], ac_packetTimer[MAX_PLAYERS];
        new tick = GetTickCount();
        if (tick - ac_packetTimer[playerid] > 1000) {
            ac_packetCount[playerid] = 0;
            ac_packetTimer[playerid] = tick;
        }
        ac_packetCount[playerid]++;
        if (ac_packetCount[playerid] > AC_NOPS_THRESHOLD) {
            AC_OnCheatDetected(playerid, AC_CHECK_NOPS, "Packet flood / NoPS");
            return 0;
        }
    }

    if (g_acCheckEnabled[AC_CHECK_INVALID_PACKET]) {
        if (packetid < 0 || packetid > 255) {
            AC_OnCheatDetected(playerid, AC_CHECK_INVALID_PACKET, "Invalid packet ID");
            return 0;
        }
    }
    return 1;
}

hook OnGameModeInit() {
    AddIncomingPacketHandler(AC_INCOMING_PACKET);
    AddPacketHandler(206, AC_PACKET_PLAYER_SYNC);
    AddPacketHandler(200, AC_PACKET_VEHICLE_SYNC);
    AddPacketHandler(207, AC_PACKET_AIM_SYNC);
    AddPacketHandler(203, AC_PACKET_BULLET_SYNC);
    AddPacketHandler(25, AC_PACKET_RPC);
    return 1;
}

YCMD:acsettingslegam(playerid, params[], help) {
    if (!IsPlayerAdmin(playerid)) return 0;

    new totalItems = AC_CHECK_COUNT;
    new dialogItems[AC_CHECK_COUNT][64];
    for (new i = 0; i < totalItems; i++) {
        format(dialogItems[i], sizeof(dialogItems[]), "%s %s",
            g_acCheckEnabled[i] ? "{00FF00}[ON]" : "{FF0000}[OFF]",
            g_acCheckNames[i]);
    }

    Dialog_OpenPaged(playerid, DIALOG_AC_SETTINGS, DIALOG_STYLE_LIST, "AC Settings",
        dialogItems, totalItems, AC_DIALOG_ITEMS_PER_PAGE, "Toggle", "Close");
    return 1;
}

hook OnDialogResponse(playerid, dialogid, response, listitem, inputtext[]) {
    if (dialogid == DIALOG_AC_SETTINGS && response) {
        static totalItems = AC_CHECK_COUNT;
        new page = GetPVarInt(playerid, "AC_DialogPage");
        new realIndex = page * AC_DIALOG_ITEMS_PER_PAGE + listitem;
        if (0 <= realIndex < totalItems) {
            g_acCheckEnabled[realIndex] = !g_acCheckEnabled[realIndex];
            new str[128];
            format(str, sizeof(str), "Anti-Cheat '%s' is now %s", g_acCheckNames[realIndex],
                g_acCheckEnabled[realIndex] ? "enabled" : "disabled");
            SendClientMessage(playerid, 0x00FF00FF, str);
            cmd_acsettingslegam(playerid, "");
        }
        return 1;
    }
    return 1;
}

stock SendDiscordWebhook(const message[]) {
    new JSON_Object:payload = json_Object();
    json_ObjectSet(payload, "content", json_String(message));
    new String:payloadStr = json_ToString(payload, 0);
    RequestJSON(AC_WEBHOOK_URL, HTTP_METHOD_POST, payloadStr, "OnWebhookResponse");
    json_Free(payload);
    strunpack(payloadStr, payloadStr);
}

forward OnWebhookResponse(Request:id, E_HTTP_STATUS:status, data[], len);
public OnWebhookResponse(Request:id, E_HTTP_STATUS:status, data[], len) {
    RequestClose(id);
}

forward AC_OnCheatDetected(playerid, cheatcode, const details[]);
public AC_OnCheatDetected(playerid, cheatcode, const details[]) {
    new name[MAX_PLAYER_NAME], str[256];
    GetPlayerName(playerid, name, sizeof(name));
    format(str, sizeof(str), "Player %s[%d] cheat #%d (%s): %s", name, playerid, cheatcode, g_acCheckNames[cheatcode], details);

    new File:logfile = fopen("anticheat.log", io_append);
    if (logfile) {
        new date[6][3], time[3];
        getdate(date[0][0], date[1][0], date[2][0]);
        gettime(time[0], time[1], time[2]);
        new timestamp[64];
        format(timestamp, sizeof(timestamp), "[%02d/%02d/%04d %02d:%02d:%02d] ", date[2][0], date[1][0], date[0][0], time[0], time[1], time[2]);
        fwrite(logfile, timestamp);
        fwrite(logfile, str);
        fwrite(logfile, "\r\n");
        fclose(logfile);
    }

    new webhookMsg[512];
    format(webhookMsg, sizeof(webhookMsg), "**Anti-Cheat Alert**\nPlayer: %s[%d]\nCheat: %s (#%d)\nDetails: %s", name, playerid, g_acCheckNames[cheatcode], cheatcode, details);
    SendDiscordWebhook(webhookMsg);

    if (cheatcode >= AC_CHECK_TELEPORT) {
        AC_OnCheatAction(playerid, cheatcode, 2);
    } else {
        AC_OnCheatAction(playerid, cheatcode, 1);
    }
    return 1;
}

forward AC_OnCheatAction(playerid, cheatcode, action);
public AC_OnCheatAction(playerid, cheatcode, action) {
    if (action == 1) {
        g_acData[playerid][acWarnings]++;
        if (g_acData[playerid][acWarnings] >= AC_MAX_WARNINGS) {
            Kick(playerid);
        }
    } else if (action == 2) {
        BanEx(playerid, "Cheating");
    }
    return 1;
}
