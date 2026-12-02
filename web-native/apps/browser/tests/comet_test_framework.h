#pragma once

#include <iostream>
#include <iomanip>
#include <cassert>
#include <cmath>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <filesystem>

#include "dom/document.h"
#include "html/html_host_parser.h"
#include "rendering/box_model.h"
#include "rendering/viewport.h"
#include "rendering/box_constraints.h"
#include "painting/colors.h"
#include "events/pointer_event.h"
#include "events/event_dispatcher.h"

namespace comet {

inline std::ostream& operator<<(std::ostream& os, const ColorRGBA& c) {
    return os << "rgba(" << (int)c.r << "," << (int)c.g << "," << (int)c.b << "," << (int)c.a << ")";
}

inline std::ostream& operator<<(std::ostream& os, TextAlign a) {
    return os << static_cast<int>(a);
}

extern int gPassCount;
extern int gFailCount;

#define EXPECT_NEAR(actual, expected, tol, msg) do { \
    float _a = (actual); \
    float _e = (expected); \
    float _t = (tol); \
    if (std::abs(_a - _e) <= _t) { \
        ::comet::gPassCount++; \
    } else { \
        ::comet::gFailCount++; \
        std::cerr << "  [\033[31mFAIL\033[0m] " << (msg) << " -> Expected: " << _e << ", Got: " << _a << " (diff: " << std::abs(_a - _e) << ")" << std::endl; \
    } \
} while(0)

#define EXPECT_EQ(actual, expected, msg) do { \
    if ((actual) == (expected)) { \
        ::comet::gPassCount++; \
    } else { \
        ::comet::gFailCount++; \
        std::cerr << "  [\033[31mFAIL\033[0m] " << (msg) << " -> Expected: " << (expected) << ", Got: " << (actual) << std::endl; \
    } \
} while(0)

#define EXPECT_TRUE(cond, msg) do { \
    if (cond) { \
        ::comet::gPassCount++; \
    } else { \
        ::comet::gFailCount++; \
        std::cerr << "  [\033[31mFAIL\033[0m] " << (msg) << std::endl; \
    } \
} while(0)

inline std::shared_ptr<Node> findFirst(std::shared_ptr<Node> root, const std::function<bool(std::shared_ptr<Node>)>& predicate) {
    if (!root) return nullptr;
    if (predicate(root)) return root;
    for (auto& child : root->children) {
        auto res = findFirst(child, predicate);
        if (res) return res;
    }
    return nullptr;
}

inline std::shared_ptr<Node> findById(std::shared_ptr<Node> root, const std::string& id) {
    return findFirst(root, [&](std::shared_ptr<Node> n) {
        return n->rawAttributes.count("id") && n->rawAttributes["id"] == id;
    });
}

inline std::shared_ptr<Node> findByClass(std::shared_ptr<Node> root, const std::string& className) {
    return findFirst(root, [&](std::shared_ptr<Node> n) {
        if (!n->rawAttributes.count("class")) return false;
        std::string cls = n->rawAttributes["class"];
        return cls.find(className) != std::string::npos;
    });
}

inline std::shared_ptr<Node> findByTag(std::shared_ptr<Node> root, const std::string& tag) {
    return findFirst(root, [&](std::shared_ptr<Node> n) {
        return n->tagName == tag;
    });
}

inline std::shared_ptr<Node> parseAndLayout(const std::string& html, float vpWidth = 1024.0f, float vpHeight = 768.0f) {
    RenderViewport::setViewportSize(vpWidth, vpHeight);
    auto doc = HTMLParser::parseHTML(html);
    if (!doc || !doc->getRoot()) return nullptr;
    BoxConstraints constraints(vpWidth, vpWidth, vpHeight, vpHeight);
    RenderBoxModel::performLayout(doc->getRoot(), constraints);
    return doc->getRoot();
}

inline std::shared_ptr<Document> parseAndLayoutDoc(const std::string& html, float vpWidth = 1024.0f, float vpHeight = 768.0f) {
    RenderViewport::setViewportSize(vpWidth, vpHeight);
    auto doc = HTMLParser::parseHTML(html);
    if (!doc || !doc->getRoot()) return nullptr;
    doc->performLayout(vpWidth, vpHeight);
    return doc;
}

} // namespace comet
