#include "game.h"

//Read our entity list value
void Game::getEntityList() {
	entityList = memory::memRead<uintptr_t>(memory::moduleBase + client_dll::dwEntityList);
}
void Game::getMap() {
	//Based on the cs2 module dumper - we know the map name is found in matchmaking dll
	//We find this structure in the cs2 dumper
	uintptr_t mapPtr = memory::memRead<uintptr_t>(memory::matchmakingBase + matchmaking_dll::dwGameTypes + matchmaking_dll::dwGameTypes_mapName);
	//Read our map directly in to our structure
	memory::memRead(mapPtr + 0x4, &map, sizeof(map));
}

//This returns the pointer to an entity on the entityList. We use this when we know the index of the entity we want, such as players (1-64)
uintptr_t Game::getEntity(int index) {
	//Entity list is made of an array of "chunks" which start at entityList + 0x10.
	//Each chunk hold 512 entities, so we use a bit shift to find our chunk. This is the same as "index / 512"
	//We multiply our chunk number by the size of a chunk pointer (8 bytes) to get our offset in the chunk array
	//We use bitwise arithmetic because thats how it shows up when reverse engineering with IDA. We could also just use the division and modulo operators
	uintptr_t chunk = memory::memRead<uintptr_t>(entityList + (0x8 * (index >> 9) + 0x10));
	if (!chunk) return 0;
	//The identity is the slot inside the chunk we are looking at. It holds a pointer to the object on our entity list
	//Index & 0x1FF is equivalent to index % 512
	uintptr_t identity = chunk + 0x70 * (index & 0x1FF);
	//Read the pointer to our entity object
	return memory::memRead<uintptr_t>(identity);
}
//Similar to before, this returns a pointer to an object on our entityList, but we are starting from a handle to an entity
uintptr_t Game::getEntityFromHandle(uint32_t handle) {
	//make sure we have a valid handle
	if (handle == 0xFFFFFFFF) return 0;
	//The handle is broken in to different sections. The lowest 15 bits are the index of the given entity, and thats all we care about for our use case. The rest of the bits are just a serialized identifier.
	uint32_t index = handle & 0x7FFF;
	//Same logic as before
	uintptr_t chunk = memory::memRead<uintptr_t>(entityList + (0x8 * (index >> 9) + 0x10));
	if (!chunk) return 0;
	uintptr_t identity = chunk + 0x70 * (index & 0x1FF);
	return memory::memRead<uintptr_t>(identity);
}
//This function reads in the player data we want to display on our radar
void Game::getPlayers() {
	//Get Local player first - we will need to find the local team number for rendering later
	localPlayer.controller = memory::memRead<uintptr_t>(memory::moduleBase + client_dll::dwLocalPlayerController);
	localPlayer.pawn = memory::memRead<uintptr_t>(memory::moduleBase + client_dll::dwLocalPlayerPawn);
	//Local team
	localPlayer.team = memory::memRead<uint8_t>(localPlayer.controller + client_dll::m_iTeamNum);
	//Position
	memory::memRead(localPlayer.pawn + client_dll::m_vOldOrigin, &localPlayer.position, sizeof(vector3));

	//Loop through player indices and read data we want
	for (int i = 1; i <= 64; i++) {
		//Start out by getting each players controller and pawn
		Player p;
		//The controller is a pointer to the CCSPlayerController object in the entity list which holds our players name, team, and color value
		p.controller = getEntity(i);
		if (!p.controller) continue;
		//The pawn is the players C_CSPlayerPawn object, which holds things like health, position, view angles and weapons.
		uint32_t pawnHandle = memory::memRead<uint32_t>(p.controller + client_dll::m_hPlayerPawn);
		p.pawn = getEntityFromHandle(pawnHandle);
		

		//Get players name
		uintptr_t nameAddress = memory::memRead<uintptr_t>(p.controller + client_dll::m_sSanitizedPlayerName);
		memory::memRead(nameAddress, &p.name, sizeof(p.name));

		//Get players team
		p.team = memory::memRead<uint8_t>(p.controller + client_dll::m_iTeamNum);

		//Get players health
		p.health = memory::memRead<int32_t>(p.pawn + client_dll::m_iHealth);

		//Player position
		memory::memRead(p.pawn + client_dll::m_vOldOrigin, &p.position, sizeof(vector3));

		//Player color
		p.color = memory::memRead<int32_t>(p.controller + client_dll::m_iCompTeammateColor);

		//View Angles
		memory::memRead(p.pawn + client_dll::m_angEyeAngles, &p.viewAngle, sizeof(vector3));

		//Weapon services is a pointer to a struct that holds our weapon data
		p.weaponServices = memory::memRead<uintptr_t>(p.pawn + client_dll::m_pWeaponServices);
		//Weapon handle is just a handle to the players active weapon on the entity list. Discussed handles in the getEntity functions
		uint32_t weaponHandle = memory::memRead<uint32_t>(p.weaponServices + client_dll::m_hActiveWeapon);
		uintptr_t weaponController = getEntityFromHandle(weaponHandle);
		p.activeWeaponID = memory::memRead<uint16_t>(weaponController + client_dll::m_AttributeManager + client_dll::m_Item + client_dll::m_iItemDefinitionIndex);

		//Add our player object to the vector
		players.push_back(p);
	}
}

//Call all of our functions
void Game::update() {
	getEntityList();
	getMap();
	getPlayers();
}