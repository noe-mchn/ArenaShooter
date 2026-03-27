#pragma once

#include <OgrePrerequisites.h>
#include <string>
#include <vector>

class AnimatedEntity
{
public:
    AnimatedEntity(Ogre::SceneManager* sceneMgr);
    ~AnimatedEntity();

    // Load mesh from file
    bool load(const std::string& meshName);

    // Animation control
    void playAnimation(const std::string& animationName, bool loop = true);
    void stopAnimation();
    void update(float deltaTime);

    // Get available animations
    std::vector<std::string> getAnimationNames() const;

    void setAnimationSpeed(float speed);
    Ogre::SceneNode* getSceneNode() { return m_sceneNode; }
    float getAnimationSpeed() const { return m_animSpeed; }
    bool isAnimationPlaying() const { return m_isPlaying; }
    Ogre::Item* getItem() { return m_item; }

private:
    Ogre::SceneManager* m_sceneMgr;
    Ogre::SceneNode* m_sceneNode;
    Ogre::Item* m_item;

    Ogre::SkeletonInstance* m_skeleton; // For animations
    std::string m_currentAnimation;
    float m_animTime;
    float m_animSpeed;
    bool m_isPlaying;
    bool m_loop;
};