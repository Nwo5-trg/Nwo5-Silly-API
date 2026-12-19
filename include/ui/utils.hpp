#pragma once

#include "../export.hpp"
#include "setup.hpp"

namespace nwo5::ui {
    /// bounding box but works with things that override getcontenetsize
    inline cocos2d::CCRect boundingBox(cocos2d::CCNode* node) {
        return CCRectApplyAffineTransform({cocos2d::CCPoint{}, node->getContentSize()}, node->nodeToParentTransform());
    }

    /// @returns pos of node
    inline cocos2d::CCPoint pos(cocos2d::CCNode* node) {
        return node ? node->getPosition() : cocos2d::CCPointZero;
    }
    /// @returns x pos of node
    inline float x(cocos2d::CCNode* node) {
        return node ? node->getPositionX() : 0.0f;
    }
    /// @returns y pos of node
    inline float y(cocos2d::CCNode* node) {
        return node ? node->getPositionY() : 0.0f;
    }

    /// @returns content size of node
    inline cocos2d::CCSize size(cocos2d::CCNode* node) {
        return node ? node->getContentSize() : cocos2d::CCSizeZero;
    }
    /// @returns content width of node
    inline float w(cocos2d::CCNode* node) {
        return node ? node->getContentWidth() : 0.0f;
    }
    /// @returns content height of node
    inline float h(cocos2d::CCNode* node) {
        return node ? node->getContentHeight() : 0.0f;
    }
    /// @returns scaled content size of node
    inline cocos2d::CCSize ssize(cocos2d::CCNode* node) {
        return node ? node->getScaledContentSize() : cocos2d::CCSizeZero;
    }
    /// @returns scaled content width of node
    inline float sw(cocos2d::CCNode* node) {
        return node ? node->getScaledContentWidth() : 0.0f;
    }
    /// @returns scaled content height of node
    inline float sh(cocos2d::CCNode* node) {
        return node ? node->getScaledContentHeight() : 0.0f;
    }

   // negative offsets are inwards, positive offsets are outwards

    inline cocos2d::CCPoint top(cocos2d::CCRect bb, float offset = 0.0f) {
        return {bb.getMidX(), bb.getMaxY() + offset};
    }
    inline cocos2d::CCPoint top(cocos2d::CCNode* node, float offset = 0.0f) {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return top(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint bottom(cocos2d::CCRect bb, float offset = 0.0f) {
        return {bb.getMidX(), bb.getMinY() - offset};
    }
    inline cocos2d::CCPoint bottom(cocos2d::CCNode* node, float offset = 0.0f) {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return bottom(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint right(cocos2d::CCRect bb, float offset = 0.0f) {
        return {bb.getMaxX() + offset, bb.getMidY()};
    }
    inline cocos2d::CCPoint right(cocos2d::CCNode* node, float offset = 0.0f) {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return right(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint left(cocos2d::CCRect bb, float offset = 0.0f) {
        return {bb.getMinX() - offset, bb.getMidY()};
    }
    inline cocos2d::CCPoint left(cocos2d::CCNode* node, float offset = 0.0f) {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return left(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint topRight(cocos2d::CCRect bb, float offset = 0.0f) {
        return {bb.getMaxX() + offset, bb.getMaxY() + offset};
    }
    inline cocos2d::CCPoint topRight(cocos2d::CCNode* node, float offset = 0.0f) {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return topRight(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint topLeft(cocos2d::CCRect bb, float offset = 0.0f) {
        return {bb.getMinX() - offset, bb.getMaxY() + offset};
    }
    inline cocos2d::CCPoint topLeft(cocos2d::CCNode* node, float offset = 0.0f) {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return topLeft(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint bottomRight(cocos2d::CCRect bb, float offset = 0.0f) {
        return {bb.getMaxX() + offset, bb.getMinY() - offset};
    }
    inline cocos2d::CCPoint bottomRight(cocos2d::CCNode* node, float offset = 0.0f) {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return bottomRight(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint bottomLeft(cocos2d::CCRect bb, float offset = 0.0f) {
        return {bb.getMinX() - offset, bb.getMinY() - offset};
    }
    inline cocos2d::CCPoint bottomLeft(cocos2d::CCNode* node, float offset = 0.0f) {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return bottomLeft(boundingBox(node), offset);
    }

    inline cocos2d::CCPoint mid(cocos2d::CCNode* node, cocos2d::CCNode* otherNode) {
        return (pos(node) + pos(otherNode)) / 2;
    }
    inline float midX(cocos2d::CCNode* node, cocos2d::CCNode* otherNode) {
        return (x(node) + x(otherNode)) / 2;
    }
    inline float midY(cocos2d::CCNode* node, cocos2d::CCNode* otherNode) {
        return (y(node) + y(otherNode)) / 2;
    }

    inline cocos2d::CCSize winSize() {
        static auto director = cocos2d::CCDirector::get();
        return director->getWinSize();
    }
    inline float winWidth() {
        return winSize().width;
    }
    inline float winHeight() {
        return winSize().height;
    }

    template<typename T>
    auto node(Setup<T> setup) {
        return setup.get();
    }
}