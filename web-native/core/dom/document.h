#pragma once

#include "dom/node.h"
#include "rendering/box_model.h"
#include "painting/box_decoration.h"
#include "events/pointer_event.h"
#include "events/event_dispatcher.h"
#include <memory>
#include <unordered_map>
#include <string>
#include <functional>

namespace comet {

class Document {
public:
    Document();
    ~Document() = default;

    std::shared_ptr<Node> createElement(const std::string& tagName);
    std::shared_ptr<Node> createTextNode(const std::string& text);
    std::shared_ptr<Node> getNodeById(int64_t id);

    void setRoot(std::shared_ptr<Node> root);
    std::shared_ptr<Node> getRoot() const { return m_root; }

    void setStyleApplier(std::function<void(Document*, float)> applier) {
        m_styleApplier = applier;
    }
    void applyResponsiveStyles(float viewportWidth);

    // Single custom flex solver. Kept as no-op for compatibility.
    void setLayoutMode(int = 0) {}
    int getLayoutMode() const { return 0; }

    void performLayout(float viewportWidth, float viewportHeight);
    void paint(SkCanvas* canvas);

    std::shared_ptr<Node> hitTest(float x, float y);
    EventDispatchResult dispatchPointerEvent(PointerEvent& event);
    EventDispatchResult dispatchKeyboardEvent(KeyboardEvent& event);

    bool setFocusedNode(std::shared_ptr<Node> node);
    std::shared_ptr<Node> getFocusedNode() const;
    void clearFocus();
    bool focusNext();
    bool focusPrevious();

    bool advanceScrollAnimations(double nowMs) { return m_dispatcher.advanceScrollAnimations(nowMs); }
    SmoothScrollAnimator& getScrollAnimator() { return m_dispatcher.getScrollAnimator(); }

    EventDispatcher& getEventDispatcher() { return m_dispatcher; }

private:
    std::shared_ptr<Node> m_root;
    std::unordered_map<int64_t, std::shared_ptr<Node>> m_nodeMap;
    int64_t m_nextId{1};
    std::function<void(Document*, float)> m_styleApplier{nullptr};
    EventDispatcher m_dispatcher;

    std::shared_ptr<Node> hitTestRecursive(std::shared_ptr<Node> node, float x, float y);
};

// Alias for compatibility
using CometDOMTree = Document;

} // namespace comet
