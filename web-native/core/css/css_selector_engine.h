#pragma once

#include "dom/node.h"
#include <string>
#include <vector>
#include <memory>

namespace comet {

enum class PseudoType {
    None,
    Before,
    After,
    FirstLetter,
    FirstLine
};

struct SelectorToken {
    char combinator{' '}; // ' ' (descendant), '>' (child), '~' (sibling), '+' (adjacent sibling)
    std::string singleSel;
};

class CSSSelectorEngine {
public:
    static PseudoType extractPseudoType(std::string& selector);
    static std::vector<SelectorToken> tokenizeSelector(const std::string& selector);
    static bool matchesSingle(std::string sel, const std::shared_ptr<Node>& node);
    static bool matches(const std::string& selector, const std::shared_ptr<Node>& node);
};

} // namespace comet
