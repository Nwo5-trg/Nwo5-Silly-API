#pragma once

#include "../export.hpp"
#include "setup.hpp"

namespace nwo5::ui {
    /// bounding box but works with things that override getcontenetsize
    inline cocos2d::CCRect boundingBox(cocos2d::CCNode* node) noexcept {
        return CCRectApplyAffineTransform({cocos2d::CCPoint{}, node->getContentSize()}, node->nodeToParentTransform());
    }

    /// @returns pos of node
    inline cocos2d::CCPoint pos(cocos2d::CCNode* node) noexcept {
        return node ? node->getPosition() : cocos2d::CCPointZero;
    }
    /// @returns x pos of node
    inline float x(cocos2d::CCNode* node) noexcept {
        return node ? node->getPositionX() : 0.0f;
    }
    /// @returns y pos of node
    inline float y(cocos2d::CCNode* node) noexcept {
        return node ? node->getPositionY() : 0.0f;
    }

    /// @returns content size of node
    inline cocos2d::CCSize size(cocos2d::CCNode* node) noexcept {
        return node ? node->getContentSize() : cocos2d::CCSizeZero;
    }
    /// @returns content width of node
    inline float w(cocos2d::CCNode* node) noexcept {
        return node ? node->getContentWidth() : 0.0f;
    }
    /// @returns content height of node
    inline float h(cocos2d::CCNode* node) noexcept {
        return node ? node->getContentHeight() : 0.0f;
    }
    /// @returns scaled content size of node
    inline cocos2d::CCSize ssize(cocos2d::CCNode* node) noexcept {
        return node ? node->getScaledContentSize() : cocos2d::CCSizeZero;
    }
    /// @returns scaled content width of node
    inline float sw(cocos2d::CCNode* node) noexcept {
        return node ? node->getScaledContentWidth() : 0.0f;
    }
    /// @returns scaled content height of node
    inline float sh(cocos2d::CCNode* node) noexcept {
        return node ? node->getScaledContentHeight() : 0.0f;
    }

   // negative offsets are inwards, positive offsets are outwards

    inline cocos2d::CCPoint top(cocos2d::CCRect bb, float offset = 0.0f) noexcept {
        return {bb.getMidX(), bb.getMaxY() + offset};
    }
    inline cocos2d::CCPoint top(cocos2d::CCNode* node, float offset = 0.0f) noexcept {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return top(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint bottom(cocos2d::CCRect bb, float offset = 0.0f) noexcept {
        return {bb.getMidX(), bb.getMinY() - offset};
    }
    inline cocos2d::CCPoint bottom(cocos2d::CCNode* node, float offset = 0.0f) noexcept {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return bottom(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint right(cocos2d::CCRect bb, float offset = 0.0f) noexcept {
        return {bb.getMaxX() + offset, bb.getMidY()};
    }
    inline cocos2d::CCPoint right(cocos2d::CCNode* node, float offset = 0.0f) noexcept {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return right(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint left(cocos2d::CCRect bb, float offset = 0.0f) noexcept {
        return {bb.getMinX() - offset, bb.getMidY()};
    }
    inline cocos2d::CCPoint left(cocos2d::CCNode* node, float offset = 0.0f) noexcept {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return left(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint topRight(cocos2d::CCRect bb, float offset = 0.0f) noexcept {
        return {bb.getMaxX() + offset, bb.getMaxY() + offset};
    }
    inline cocos2d::CCPoint topRight(cocos2d::CCNode* node, float offset = 0.0f) noexcept {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return topRight(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint topLeft(cocos2d::CCRect bb, float offset = 0.0f) noexcept {
        return {bb.getMinX() - offset, bb.getMaxY() + offset};
    }
    inline cocos2d::CCPoint topLeft(cocos2d::CCNode* node, float offset = 0.0f) noexcept {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return topLeft(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint bottomRight(cocos2d::CCRect bb, float offset = 0.0f) noexcept {
        return {bb.getMaxX() + offset, bb.getMinY() - offset};
    }
    inline cocos2d::CCPoint bottomRight(cocos2d::CCNode* node, float offset = 0.0f) noexcept {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return bottomRight(boundingBox(node), offset);
    }
    inline cocos2d::CCPoint bottomLeft(cocos2d::CCRect bb, float offset = 0.0f) noexcept {
        return {bb.getMinX() - offset, bb.getMinY() - offset};
    }
    inline cocos2d::CCPoint bottomLeft(cocos2d::CCNode* node, float offset = 0.0f) noexcept {
        if (!node) {
            return cocos2d::CCPointZero;
        }

        return bottomLeft(boundingBox(node), offset);
    }

    inline cocos2d::CCPoint mid(cocos2d::CCNode* node, cocos2d::CCNode* otherNode) noexcept {
        return (pos(node) + pos(otherNode)) / 2;
    }
    inline float midX(cocos2d::CCNode* node, cocos2d::CCNode* otherNode) noexcept {
        return (x(node) + x(otherNode)) / 2;
    }
    inline float midY(cocos2d::CCNode* node, cocos2d::CCNode* otherNode) noexcept {
        return (y(node) + y(otherNode)) / 2;
    }

    inline cocos2d::CCSize winSize() noexcept {
        static auto director = cocos2d::CCDirector::get();
        return director->getWinSize();
    }
    inline float winWidth() noexcept {
        return winSize().width;
    }
    inline float winHeight() noexcept {
        return winSize().height;
    }

    inline cocos2d::CCPoint toAnchor(geode::Anchor anchor) noexcept {
        switch (anchor) {
            case geode::Anchor::TopLeft: return TOP_LEFT_ANCHOR;
            case geode::Anchor::Top: return TOP_CENTER_ANCHOR;
            case geode::Anchor::TopRight: return TOP_RIGHT_ANCHOR;
            case geode::Anchor::Right: return RIGHT_CENTER_ANCHOR;
            case geode::Anchor::BottomRight: return BOTTOM_RIGHT_ANCHOR;
            case geode::Anchor::Bottom: return BOTTOM_CENTER_ANCHOR;
            case geode::Anchor::BottomLeft: return BOTTOM_LEFT_ANCHOR;
            case geode::Anchor::Left: return LEFT_CENTER_ANCHOR;
            default: return CENTER_ANCHOR;
        }
    }

    template<typename T>
    auto node(Setup<T> setup) {
        return setup.get();
    }
}