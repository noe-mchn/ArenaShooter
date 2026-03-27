#pragma once

#include "BaseState.h"

class Player;

// ---------- IDLE ----------
class IdleState : public BaseState
{
public:
    PlayerState GetType() const override { return PlayerState::Idle; }

    void Update(Player& player, float deltaTime) override;
    void OnEnter(Player& player) override;
};

// ---------- MOVE ----------
class MoveState : public BaseState
{
public:
    PlayerState GetType() const override { return PlayerState::Move; }

    void Update(Player& player, float deltaTime) override;
    void OnEnter(Player& player) override;

};

// ---------- JUMP ----------
class JumpState : public BaseState
{
public:
    PlayerState GetType() const override { return PlayerState::Jump; }

    void OnEnter(Player& player) override;
    void Update(Player& player, float deltaTime) override;
};

// ---------- FALL ----------
class FallState : public BaseState
{
public:
    PlayerState GetType() const override { return PlayerState::Fall; }

    void OnEnter(Player& player) override;
    void Update(Player& player, float deltaTime) override;
};