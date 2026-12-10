/*
ModHooks.h - small generic hooks a mod's menu code can use without touching the stock screens
Tactical Force P15ax.1. No mod names here: the fork still builds without any mod.

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/
#pragma once

struct netadr_s;
typedef struct netadr_s netadr_t;

namespace ModHooks
{
// A short line the main menu draws in the bottom-right corner, one line above the engine's own version line.
// Copies at most 63 bytes into a zero-initialised static buffer (so static-init order does not matter); nullptr or "" draws nothing.
void SetMainCornerText( const char *text );
const char *MainCornerText();

// A function the menu runs once at the end of UI_Init (engine functions are usable then). Optional; nullptr clears it.
typedef void ( *InitCallback )( void );
void SetInitCallback( InitCallback fn );
void RunInitCallback();

// A function the menu runs every frame (UI_UpdateMenu), also while a game is running. Optional; nullptr clears it. A mod uses it for timed work (its test driver).
void SetFrameCallback( InitCallback fn );
void RunFrameCallback();

// Where the engine's found servers go (UI_AddServerToList: LAN broadcast answers, master list answers, server info queries). When a sink is set the stock server browser gets
// nothing and the sink gets every ( address, info string ); nullptr clears it. A mod's own server list uses it.
typedef void ( *ServerListSink )( netadr_t adr, const char *info );
void SetServerListSink( ServerListSink fn );
ServerListSink GetServerListSink();
}
