#pragma once

#include "Libraries.h"
#include "Command-Hub.h"

class Network
{
	public:
		
		static bool Ping_Network_Connection()
		{
			return Git::Ping_Network();
		}
};