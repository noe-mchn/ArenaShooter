#pragma once
#include "PlayerStates.h"

class Player;
class BaseState;

class StateMachine
{
public:
    void Init(Player& player, BaseState* initialState);
    void Update(Player& player, float deltaTime);
    void ChangeState(Player& player, BaseState* newState);

    BaseState* GetIdleState() { return &m_idle; }
    BaseState* GetMoveState() { return &m_move; }
    BaseState* GetJumpState() { return &m_jump; }
    BaseState* GetFallState() { return &m_fall; }
    PlayerState GetCurrentState() const { return currentState; }


private:
    BaseState* m_currentState = nullptr;
    PlayerState currentState = PlayerState::Idle;

    IdleState  m_idle;
    MoveState  m_move;
    JumpState  m_jump;
    FallState  m_fall;
};
