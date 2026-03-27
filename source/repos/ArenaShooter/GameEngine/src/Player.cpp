#include "Player.h"
#include "AnimatedEntity.h"
#include <OgreCamera.h>
#include <OgreMath.h>
#include <OgreQuaternion.h>
#include <OgreSceneNode.h>
#include <OgreRoot.h>
#include <OgreHlmsManager.h>
#include <OgreHlmsPbs.h>
#include <OgreHlmsPbsDatablock.h>

Player::Player(Ogre::SceneManager* sceneMgr, Ogre::Camera* camera, StateMachine& stateMachine)
    : m_sceneMgr(sceneMgr)
    , m_camera(camera)
    , m_state_machine(stateMachine)
    , m_arms(nullptr)
    , m_current_weapon(nullptr)
    , m_yaw(0.0f)
    , m_pitch(0.0f)
    , m_moveSpeed(200.0f)
    , m_mouseSensitivity(0.002f)
    , m_gravity(98.0f)
    , m_groundLevel(0.0f)
    , m_verticalVelocity(0.0f)
    , m_jumpForce(80.0f)
    , m_moveForward(false)
    , m_moveBackward(false)
    , m_moveRight(false)
    , m_moveLeft(false)
    , m_jumping(false)
    , m_isGrounded(false)
    , m_canJump(true)
    , m_is_Firing(false)
{
    m_camera->setFOVy(Ogre::Radian(Ogre::Degree(70.0f)));
    m_state_machine.Init(*this, m_state_machine.GetIdleState());
    loadArms();
}

Player::~Player()
{
    if (m_arms)
    {
        delete m_arms;
        m_arms = nullptr;
    }
}

void Player::loadArms()
{
    m_current_weapon = &m_assault_rifle;
    m_arms = new AnimatedEntity(m_sceneMgr);

    // Load mesh from Player subdirectory
    if (!m_arms->load("Mesh.mesh"))
    {
        delete m_arms;
        m_arms = nullptr;
        return;
    }

    // Play first available animation
    auto animations = m_arms->getAnimationNames();
    if (!animations.empty())
        m_arms->playAnimation(animations[0], true);

    // Scale down arms for FPS view
    m_arms->getSceneNode()->setScale(0.5f, 0.5f, 0.5f);

    applyArmsMaterials("arm_Base_color.png");
}

void Player::applyArmsMaterials(const std::string& filename)
{
    if (!m_arms || !m_arms->getItem())
        return;

    Ogre::HlmsManager* hlmsMgr = Ogre::Root::getSingleton().getHlmsManager();
    Ogre::HlmsPbs* hlmsPbs = static_cast<Ogre::HlmsPbs*>(hlmsMgr->getHlms(Ogre::HLMS_PBS));

    // Material for main mesh
    Ogre::String datablockName = "PlayerArmsMat_0";
    Ogre::HlmsPbsDatablock* datablock = static_cast<Ogre::HlmsPbsDatablock*>(
        hlmsPbs->createDatablock(datablockName, datablockName,
            Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec()));

    datablock->setWorkflow(Ogre::HlmsPbsDatablock::MetallicWorkflow);

    try
    {
        datablock->setTexture(Ogre::PBSM_DIFFUSE, filename);
    }
    catch (...)
    {
        datablock->setDiffuse(Ogre::Vector3(0.8f, 0.8f, 0.8f));
    }

    datablock->setRoughness(0.55f);
    datablock->setMetalness(0.0f);
    m_arms->getItem()->setDatablock(datablock);
}

void Player::update(float timeSinceLast)
{
    if (!m_camera)
        return;

    // Calculate movement direction
    Ogre::Vector3 forward = m_camera->getDirection();
    forward.y = 0;
    forward.normalise();

    Ogre::Vector3 right = m_camera->getRight();
    right.y = 0;
    right.normalise();

    Ogre::Vector3 movement(0, 0, 0);

    if (m_moveForward)
        movement += forward;
    if (m_moveBackward)
        movement -= forward;
    if (m_moveLeft)
        movement -= right;
    if (m_moveRight)
        movement += right;

    if (movement.length() > 0)
        movement.normalise();

    m_camera->move(movement * m_moveSpeed * timeSinceLast);

    // Ground check
    Ogre::Vector3 currentPos = m_camera->getPosition();
    m_isGrounded = (currentPos.y <= m_groundLevel + 0.1f);

    if (m_isGrounded && !m_jumping)
    {
        m_canJump = true;
        m_verticalVelocity = 0.0f;
    }

    // Gravity
    if (!m_isGrounded)
        m_verticalVelocity -= m_gravity * timeSinceLast;
    else
        currentPos.y = m_groundLevel;

    currentPos.y += m_verticalVelocity * timeSinceLast;
    m_camera->setPosition(currentPos);

    m_state_machine.Update(*this, timeSinceLast);

    // Update weapon
    if (m_current_weapon)
    {
        m_current_weapon->update(timeSinceLast);

        // Shoot when firing
        if (m_is_Firing)
        {
            Ogre::Vector3 shootDir = m_camera->getDirection();
            Ogre::SceneNode* playerNode = m_sceneMgr->getRootSceneNode()->createChildSceneNode();
            playerNode->setPosition(m_camera->getPosition());
            playerNode->setOrientation(m_camera->getOrientation());

            m_current_weapon->shoot(m_sceneMgr, playerNode, shootDir);
        }
    }

    // Update arms
    if (m_arms)
    {
        m_arms->update(timeSinceLast);

        Ogre::SceneNode* armsNode = m_arms->getSceneNode();

        Ogre::Vector3 cameraPos = m_camera->getPosition();
        Ogre::Quaternion cameraOrientation = m_camera->getOrientation();
        Ogre::Quaternion axisCorrection(Ogre::Degree(-110), Ogre::Vector3::UNIT_X);
        Ogre::Quaternion finalOrientation = cameraOrientation * axisCorrection;

        Ogre::Vector3 armsOffset(0.f, -10.f, -3.f);
        Ogre::Vector3 worldOffset = cameraOrientation * armsOffset;

        armsNode->setPosition(cameraPos + worldOffset);
        armsNode->setOrientation(finalOrientation);
    }
}

void Player::handleKeyPress(const SDL_KeyboardEvent& arg)
{
    if (arg.keysym.scancode == SDL_SCANCODE_W)
        m_moveForward = true;
    if (arg.keysym.scancode == SDL_SCANCODE_S)
        m_moveBackward = true;
    if (arg.keysym.scancode == SDL_SCANCODE_A)
        m_moveLeft = true;
    if (arg.keysym.scancode == SDL_SCANCODE_D)
        m_moveRight = true;

    if (arg.keysym.scancode == SDL_SCANCODE_SPACE && m_isGrounded && m_canJump)
    {
        m_verticalVelocity = m_jumpForce;
        m_jumping = true;
        m_canJump = false;
    }

    if (arg.keysym.scancode == SDL_SCANCODE_1) m_current_weapon = &m_assault_rifle;
    if (arg.keysym.scancode == SDL_SCANCODE_2) m_current_weapon = &m_shotgun;
    if (arg.keysym.scancode == SDL_SCANCODE_3) m_current_weapon = &m_sniper_rifle;
}

void Player::handleKeyRelease(const SDL_KeyboardEvent& arg)
{
    if (arg.keysym.scancode == SDL_SCANCODE_W)
        m_moveForward = false;
    if (arg.keysym.scancode == SDL_SCANCODE_S)
        m_moveBackward = false;
    if (arg.keysym.scancode == SDL_SCANCODE_A)
        m_moveLeft = false;
    if (arg.keysym.scancode == SDL_SCANCODE_D)
        m_moveRight = false;
    if (arg.keysym.scancode == SDL_SCANCODE_SPACE)
        m_jumping = false;
}

void Player::handleMouseMove(const SDL_Event& arg)
{
    if (!m_camera)
        return;

    float dx = arg.motion.xrel * m_mouseSensitivity;
    float dy = arg.motion.yrel * m_mouseSensitivity;

    m_yaw -= dx;
    m_pitch -= dy;

    // Clamp pitch
    if (m_pitch > Ogre::Math::PI / 2 - 0.01f)
        m_pitch = Ogre::Math::PI / 2 - 0.01f;
    if (m_pitch < -Ogre::Math::PI / 2 + 0.01f)
        m_pitch = -Ogre::Math::PI / 2 + 0.01f;

    Ogre::Quaternion rotation = Ogre::Quaternion(Ogre::Radian(m_yaw), Ogre::Vector3::UNIT_Y) *
        Ogre::Quaternion(Ogre::Radian(m_pitch), Ogre::Vector3::UNIT_X);

    m_camera->setOrientation(rotation);
}

void Player::handleMousePress(const SDL_MouseButtonEvent& arg)
{
    if (arg.button == SDL_BUTTON_LEFT)
        m_is_Firing = true;
}

void Player::handleMouseRelease(const SDL_MouseButtonEvent& arg)
{
    if (arg.button == SDL_BUTTON_LEFT)
        m_is_Firing = false;
}

Ogre::Vector3 Player::getPosition() const
{
    if (!m_camera)
        return Ogre::Vector3::ZERO;

    return m_camera->getPosition();
}