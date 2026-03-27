#pragma once

#include <OgrePrerequisites.h>
#include <OgreVector3.h>
#include <SDL_events.h>
#include "StateMachine.h"
#include "Weapons.h"

class AnimatedEntity;

class Player
{
public:
    Player(Ogre::SceneManager* sceneMgr, Ogre::Camera* camera, StateMachine& stateMachine);
    ~Player();

    // Main update loop
    void update(float timeSinceLast);

    // Input handling
    void handleKeyPress(const SDL_KeyboardEvent& arg);
    void handleKeyRelease(const SDL_KeyboardEvent& arg);
    void handleMouseMove(const SDL_Event& arg);
    void handleMousePress(const SDL_MouseButtonEvent& arg);
    void handleMouseRelease(const SDL_MouseButtonEvent& arg);

    // Getters
    Ogre::Vector3 getPosition() const;
    bool getMoveForward() const { return m_moveForward; }
    bool getMoveBackward() const { return m_moveBackward; }
    bool getMoveRight() const { return m_moveRight; }
    bool getMoveLeft() const { return m_moveLeft; }
    bool getIsJumping() const { return m_jumping; }
    bool getIsGrounded() const { return m_isGrounded; }
    bool getCanJump() const { return m_canJump; }
    bool getIsFiring() const { return m_is_Firing; }
    float getVerticalVelocity() const { return m_verticalVelocity; }
    float getJumpForce() const { return m_jumpForce; }

    AnimatedEntity* getArms() { return m_arms; }
    StateMachine& getState() { return m_state_machine; }

private:
    void loadArms();
    void applyArmsMaterials(const std::string& filename);
    void loadMats(const std::string& meshPath);

    // Core references
    Ogre::SceneManager* m_sceneMgr;
    Ogre::Camera* m_camera;
    StateMachine& m_state_machine;

    // Arms
    AnimatedEntity* m_arms;

    // Weapons
    Weapon* m_current_weapon;
    assault_rifle m_assault_rifle;
    shotgun m_shotgun;
    sniper_rifle m_sniper_rifle;

    // Camera rotation
    float m_yaw;
    float m_pitch;

    // Movement parameters
    float m_moveSpeed;
    float m_mouseSensitivity;
    float m_gravity;
    float m_groundLevel;
    float m_verticalVelocity;
    float m_jumpForce;

    // Movement state
    bool m_moveForward;
    bool m_moveBackward;
    bool m_moveRight;
    bool m_moveLeft;
    bool m_jumping;
    bool m_isGrounded;
    bool m_canJump;
    bool m_is_Firing;

    Ogre::SceneNode* m_muzzleNode;
};