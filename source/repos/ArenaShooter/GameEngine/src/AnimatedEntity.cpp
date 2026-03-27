#include "AnimatedEntity.h"
#include <OgreSceneManager.h>
#include <OgreItem.h>
#include <OgreSceneNode.h>
#include <OgreMesh2.h>
#include "Animation/OgreSkeletonAnimation.h"
#include "Animation/OgreSkeletonInstance.h"
#include "fstream"

AnimatedEntity::AnimatedEntity(Ogre::SceneManager* sceneMgr)
    : m_sceneMgr(sceneMgr)
    , m_sceneNode(nullptr)
    , m_item(nullptr)
    , m_skeleton(nullptr)
    , m_animTime(0.0f)
    , m_animSpeed(1.0f)
    , m_isPlaying(false)
    , m_loop(true)
{
    // Create scene node to hold this entity
    m_sceneNode = m_sceneMgr->getRootSceneNode(Ogre::SCENE_DYNAMIC)
        ->createChildSceneNode(Ogre::SCENE_DYNAMIC);
}

AnimatedEntity::~AnimatedEntity()
{
    if (m_sceneMgr && m_item)
        m_sceneMgr->destroyItem(m_item);

    if (m_sceneNode && m_sceneMgr)
        m_sceneMgr->destroySceneNode(m_sceneNode);
}

bool AnimatedEntity::load(const std::string& meshName)
{
    try
    {
        // Load main mesh
        m_item = m_sceneMgr->createItem(meshName,
            Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME,
            Ogre::SCENE_DYNAMIC);

        m_sceneNode->attachObject(m_item);
        m_skeleton = m_item->getSkeletonInstance();

        return true;
    }
    catch (Ogre::Exception& e)
    {
        return false;
    }
}

void AnimatedEntity::playAnimation(const std::string& animationName, bool loop)
{
    if (!m_skeleton)
        return;

    // Get animation by name
    Ogre::SkeletonAnimation* animation = m_skeleton->getAnimation(animationName);
    if (!animation)
        return;

    // Start playing the animation
    animation->setEnabled(true);
    animation->setLoop(loop);

    m_currentAnimation = animationName;
    m_animTime = 0.0f;
    m_isPlaying = true;
    m_loop = loop;
}

void AnimatedEntity::stopAnimation()
{
    if (!m_skeleton || m_currentAnimation.empty())
        return;

    // Disable current animation
    Ogre::SkeletonAnimation* animation = m_skeleton->getAnimation(m_currentAnimation);
    if (animation)
        animation->setEnabled(false);

    m_isPlaying = false;
}

void AnimatedEntity::update(float deltaTime)
{
    if (!m_isPlaying || !m_skeleton || m_currentAnimation.empty())
        return;

    Ogre::SkeletonAnimation* animation = m_skeleton->getAnimation(m_currentAnimation);
    if (!animation)
        return;

    // Update animation time
    animation->addTime(deltaTime * m_animSpeed);
    m_animTime += deltaTime * m_animSpeed;

    float duration = animation->getDuration();

    if (m_loop)
    {
        // Loop animation by wrapping time
        while (m_animTime > duration)
            m_animTime -= duration;
    }
    else
    {
        // Stop at end if not looping
        if (m_animTime >= duration)
        {
            m_animTime = duration;
            m_isPlaying = false;
        }
    }
}

std::vector<std::string> AnimatedEntity::getAnimationNames() const
{
    std::vector<std::string> names;

    if (!m_skeleton)
        return names;

    // Get all available animations
    const Ogre::SkeletonAnimationVec& animations = m_skeleton->getAnimations();

    for (const auto& anim : animations)
    {
        names.push_back(anim.getName().getFriendlyText());
    }

    return names;
}

void AnimatedEntity::setAnimationSpeed(float speed)
{
    m_animSpeed = speed;
}