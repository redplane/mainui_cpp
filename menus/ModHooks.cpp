/*
ModHooks.cpp - see ModHooks.h

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/

#include "ModHooks.h"

namespace ModHooks
{
static char s_cornerText[64];	// zero-initialised static storage
static InitCallback s_initCallback;
static InitCallback s_frameCallback;
static ServerListSink s_serverListSink;

void SetMainCornerText( const char *text )
{
	int i = 0;
	if( text )
		for( ; i < 63 && text[i]; i++ )
			s_cornerText[i] = text[i];
	s_cornerText[i] = '\0';
}

const char *MainCornerText()
{
	return s_cornerText;
}

void SetInitCallback( InitCallback fn )
{
	s_initCallback = fn;
}

void SetFrameCallback( InitCallback fn )
{
	s_frameCallback = fn;
}

void RunFrameCallback()
{
	if( s_frameCallback )
		s_frameCallback();
}

void SetServerListSink( ServerListSink fn )
{
	s_serverListSink = fn;
}

ServerListSink GetServerListSink()
{
	return s_serverListSink;
}

void RunInitCallback()
{
	if( s_initCallback )
		s_initCallback();
}
}
