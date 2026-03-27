#pragma once

#include "PlayerStateList.h"

class Player;

class BaseState
{
public:
    virtual ~BaseState() = default;

    virtual void OnEnter(Player& player) {}
    virtual void OnExit(Player& player) {}
    virtual void Update(Player& player, float deltaTime) = 0;

    virtual PlayerState GetType() const = 0;
};
