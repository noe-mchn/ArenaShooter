#include "PlayerStates.h"
#include "Player.h"
#include "StateMachine.h"

// =====================================================
// IDLE STATE
// =====================================================*

void IdleState::OnEnter(Player& player)
{
//    playAnimation(IdleAnimation, true); to create to handle animation
}

void IdleState::Update(Player& player, float deltaTime)
{
    if (player.getMoveForward() || player.getMoveBackward() ||
        player.getMoveLeft() || player.getMoveRight())
    {
        player.getState().ChangeState(
            player,
            player.getState().GetMoveState()
        );
        return;
    }

    if (player.getIsJumping() && player.getIsGrounded())
    {
        player.getState().ChangeState(
            player,
            player.getState().GetJumpState()
        );
        return;
    }

    if (!player.getIsGrounded())
    {
        player.getState().ChangeState(
            player,
            player.getState().GetFallState()
        );
        return;
    }

}

// =====================================================
// MOVE STATE
// =====================================================
void MoveState::Update(Player& player, float deltaTime)
{
    if (!(player.getMoveForward() || player.getMoveBackward() ||
        player.getMoveLeft() || player.getMoveRight()))
    {
        player.getState().ChangeState(
            player,
            player.getState().GetIdleState()
        );
        return;
    }

    // Jump
    if (player.getIsJumping() && player.getIsGrounded())
    {
        player.getState().ChangeState(
            player,
            player.getState().GetJumpState()
        );
        return;
    }

    // Chute
    if (!player.getIsGrounded())
    {
        player.getState().ChangeState(
            player,
            player.getState().GetFallState()
        );
        return;
    }
}

void MoveState::OnEnter(Player& player)
{
//    playAnimation(MoveAnimation, true); to create to handle animation
}

// =====================================================
// JUMP STATE
// =====================================================
void JumpState::OnEnter(Player& player)
{
    //playAnimation(JumpAnimation, false); to create to handle animation

    float verticalVelocity = player.getVerticalVelocity();
    verticalVelocity = player.getJumpForce();
}

void JumpState::Update(Player& player, float deltaTime)
{
    if (player.getVerticalVelocity() <= 0.0f)
    {
        player.getState().ChangeState(
            player,
            player.getState().GetFallState()
        );
    }
}

// =====================================================
// FALL STATE
// =====================================================
void FallState::Update(Player& player, float deltaTime)
{
    if (player.getIsGrounded())
    {
        if (player.getMoveForward() || player.getMoveBackward() ||
            player.getMoveLeft() || player.getMoveRight())
        {
            player.getState().ChangeState(
                player,
                player.getState().GetMoveState()
            );
        }
        else
        {
            player.getState().ChangeState(
                player,
                player.getState().GetIdleState()
            );
        }
    }
}

void FallState::OnEnter(Player& player)
{
    //playAnimation(FallAnimation, true); to create to handle animation
}