#pragma once
#include "imgui.h"
#include "../Core/AppState.h"

using namespace std;

class BaseView {
public:
    virtual ~BaseView() = default;
    virtual void Render() = 0;
};
