#include "StateMachine.h"

void StateMachine::Init(Player& player, BaseState* initialState)
{
    m_currentState = initialState;
    currentState = m_currentState->GetType();
    m_currentState->OnEnter(player);
}

void StateMachine::Update(Player& player, float deltaTime)
{
    if (m_currentState)
        m_currentState->Update(player, deltaTime);
}

void StateMachine::ChangeState(Player& player, BaseState* newState)
{
    if (m_currentState == newState)
        return;

    if (m_currentState)
        m_currentState->OnExit(player);

    m_currentState = newState;
    currentState = m_currentState->GetType();
    m_currentState->OnEnter(player);
}
