
#pragma once

#include <vector>
#include <memory>

namespace recursion_limit {

struct TreeNode {
    std::vector<TreeNode> children;

    bool operator==(const TreeNode &) const = default;
};

struct ListNode {
    int value;
    std::unique_ptr<ListNode> next;
};

}
