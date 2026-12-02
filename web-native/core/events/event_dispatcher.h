#pragma once

#include "events/pointer_event.h"
#include "events/keyboard_event.h"
#include "rendering/scroll_animator.h"
#include <memory>
#include <vector>
#include <unordered_set>

namespace comet {

class Node;
class Document;

struct EventDispatchResult {
    bool handled{false};
    bool needsRepaint{false};
    bool needsRelayout{false};
    std::shared_ptr<Node> target{nullptr};
};

class EventDispatcher {
public:
    EventDispatcher();
    ~EventDispatcher() = default;

    // Main entry point for dispatching pointer/mouse/touch/wheel events
    EventDispatchResult dispatchPointerEvent(Document* doc, PointerEvent& event);

    // Main entry point for dispatching keyboard events (Tab, Enter, Arrows, etc.)
    EventDispatchResult dispatchKeyboardEvent(Document* doc, KeyboardEvent& event);

    // Hit Testing with scroll offsets and visual bounds
    std::shared_ptr<Node> hitTest(Document* doc, float clientX, float clientY);

    // Focus management
    bool setFocusedNode(Document* doc, std::shared_ptr<Node> node);
    bool focusNext(Document* doc);
    bool focusPrevious(Document* doc);
    void clearFocus(Document* doc);

    // Smooth Scroll Animator access
    SmoothScrollAnimator& getScrollAnimator() { return m_animator; }
    bool advanceScrollAnimations(double nowMs) { return m_animator.tick(nowMs); }

    // State getters
    std::shared_ptr<Node> getHoveredNode() const { return m_hoveredNode.lock(); }
    std::shared_ptr<Node> getActiveNode() const { return m_activeNode.lock(); }
    std::shared_ptr<Node> getFocusedNode() const { return m_focusedNode.lock(); }

    // Clear active states
    void reset();

private:
    std::weak_ptr<Node> m_hoveredNode;
    std::weak_ptr<Node> m_activeNode;
    std::weak_ptr<Node> m_downTargetNode;
    std::weak_ptr<Node> m_focusedNode;
    SmoothScrollAnimator m_animator;

    std::shared_ptr<Node> hitTestNodeRecursive(std::shared_ptr<Node> node, float x, float y, float currentScrollX, float currentScrollY);
    void updateHoverStates(std::shared_ptr<Node> newTarget, const PointerEvent& event, bool& needsRepaint);
    void handlePointerDown(std::shared_ptr<Node> target, const PointerEvent& event, bool& needsRepaint);
    void handlePointerUp(std::shared_ptr<Node> target, const PointerEvent& event, bool& needsRepaint);
    void handleWheelScroll(std::shared_ptr<Node> target, const PointerEvent& event, bool& needsRepaint, std::shared_ptr<Node> rootNode = nullptr);
    void bubbleEvent(std::shared_ptr<Node> target, const PointerEvent& event);
    void bubbleEvent(std::shared_ptr<Node> target, const KeyboardEvent& event);

    std::vector<std::shared_ptr<Node>> getAncestorPath(std::shared_ptr<Node> node);
    std::shared_ptr<Node> findNearestScrollableAncestor(std::shared_ptr<Node> target, std::shared_ptr<Node> rootNode = nullptr);
    void collectFocusableNodesRecursive(std::shared_ptr<Node> node, std::vector<std::shared_ptr<Node>>& list);
};

} // namespace comet
