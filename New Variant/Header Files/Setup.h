#pragma once

#include "Loader.h"

struct GitHub_Credentials
{
    string Email;
    string Username;
    string Repository;
    string Token;
};

void Provide_GitHub_Credentials(vector<Menu> Menus);