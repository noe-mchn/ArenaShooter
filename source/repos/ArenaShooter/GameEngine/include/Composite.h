#pragma once

#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreItem.h>
#include <vector>
#include <memory>
#include <algorithm>
#include <iostream>

namespace N
{
    class SceneObject
    {
    protected:
        Ogre::SceneManager* mSceneMgr;
        Ogre::SceneNode* mNode;
        SceneObject* mParent;
        std::string mName;

    public:
        SceneObject(const std::string& name, Ogre::SceneManager* sceneMgr, Ogre::SceneNode* parentNode = nullptr)
            : mName(name), mSceneMgr(sceneMgr), mParent(nullptr)
        {
            Ogre::SceneNode* realParent = parentNode ? parentNode : sceneMgr->getRootSceneNode();
            mNode = realParent->createChildSceneNode(Ogre::SCENE_DYNAMIC);
        }

        virtual ~SceneObject()
        {
            if (mNode)
            {
                mNode->detachAllObjects();
                mSceneMgr->destroySceneNode(mNode);
            }
        }

        Ogre::SceneNode* getNode() const
        {
            return mNode;
        }

        const std::string& getName() const
        {
            return mName;
        }

        virtual void update(float timeSinceLast) = 0;

        void setParent(SceneObject* parent)
        {
            mParent = parent;
        }

        SceneObject* getParent() const
        {
            return mParent;
        }

        void setPosition(const Ogre::Vector3& pos)
        {
            mNode->setPosition(pos);
        }

        void setScale(const Ogre::Vector3& scale)
        {
            mNode->setScale(scale);
        }

        void setOrientation(const Ogre::Quaternion& q)
        {
            mNode->setOrientation(q);
        }
    };

    template <typename T = SceneObject>
    class CompositeObject : public T
    {
    protected:
        std::vector<std::unique_ptr<T>> mChildren;

    public:
        template <typename... Args>
        CompositeObject(Args&&... args) : T(std::forward<Args>(args)...) {}

        virtual ~CompositeObject() = default;

        virtual void update(float timeSinceLast) override
        {
            for (auto& child : mChildren)
            {
                child->update(timeSinceLast);
            }
        }

        template <typename ChildType, typename... ConstructorArgs>
        ChildType* createChild(ConstructorArgs&&... args)
        {
            auto child = std::make_unique<ChildType>(std::forward<ConstructorArgs>(args)..., this->mSceneMgr, this->mNode);

            ChildType* rawPtr = child.get();
            child->setParent(this);
            mChildren.push_back(std::move(child));

            return rawPtr;
        }

        void removeChild(T* childToRemove)
        {
            auto it = std::remove_if(mChildren.begin(), mChildren.end(),
                [childToRemove](const std::unique_ptr<T>& p) { return p.get() == childToRemove; });

            if (it != mChildren.end())
            {
                mChildren.erase(it, mChildren.end());
            }
        }
    };

    class VisualItem : public SceneObject
    {
    private:
        Ogre::Item* mItem;

    public:
        VisualItem(const std::string& name, const std::string& meshName, Ogre::SceneManager* mgr, Ogre::SceneNode* parentNode)
            : SceneObject(name, mgr, parentNode)
        {
            mItem = mgr->createItem(meshName, Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME, Ogre::SCENE_DYNAMIC);
            mNode->attachObject(mItem);
        }

        void update(float timeSinceLast) override
        {
        }

        void setDatablock(const std::string& datablockName)
        {
            mItem->setDatablock(datablockName);
        }
    };
}