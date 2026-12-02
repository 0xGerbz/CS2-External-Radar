#pragma once
#include "memory.h"
#include "offsets.h"
#include <vector>

//3d vector. We will use this for position and view angles
struct vector3 {
	float x, y, z;

	vector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

//This class will hold everything we need to read in per player
struct Player {
	//The controller holds the address of the players CCSPlayerController object
	uintptr_t controller;
	//The pawn is the address of the players C_CSPlayerPawn object
	uintptr_t pawn;

	//Player values - we inherit the types of each variable from the client.dll dump
	char name[36];
	uint8_t team;
	int32_t health;
	vector3 position;
	int32_t color;
	vector3 viewAngle;
	uintptr_t weaponServices;
	uint16_t activeWeaponID;
	std::vector<uint16_t> weaponIDs;

};

//The game class holds things that belong to the game in general, not specific players
struct Game {
	public:
	Player localPlayer;
	//Pointer to our entity list. Entity list holds things like player and weapon objects
	uintptr_t entityList;
	char map[36];
	std::vector<Player> players;
	//Call all of our game functions
	void update();
	//Reads the map name into our struct
	void getMap();
	//Reads the entity list pointer
	void getEntityList();
	//Finds entity in the list using either an index or handle. A handle is a 32 bit number that contains the index in the lower 15 bits
	uintptr_t getEntity(int index);
	uintptr_t getEntityFromHandle(uint32_t handle);
	void getPlayers();
	void getActiveWeapon();
};

