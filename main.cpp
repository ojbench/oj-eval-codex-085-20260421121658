// Problem 085 - 修剪二叉树
// Build a binary tree from an extended preorder sequence where -1 denotes null,
// -2 denotes end. Node values are 0 or 1. Prune all subtrees whose values are all 0.
// Output the preorder traversal including nulls as -1 after pruning.

#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node* left;
    Node* right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Parse input into vector<int> until -2 encountered. Input may contain newlines/spaces.
static vector<long long> read_sequence() {
    vector<long long> a;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long x;
    while (cin >> x) {
        a.push_back(x);
        if (x == -2) break;
    }
    // Ensure -2 exists; if not, treat entire input as sequence.
    if (!a.empty() && a.back() != -2) a.push_back(-2);
    return a;
}

// Build tree from extended preorder sequence using index by reference.
static Node* build(const vector<long long>& a, size_t& idx) {
    if (idx >= a.size()) return nullptr;
    long long x = a[idx++];
    if (x == -2) { // should not normally be consumed here; guard anyway
        return nullptr;
    }
    if (x == -1) {
        return nullptr;
    }
    // x should be 0 or 1 according to problem statement
    Node* root = new (std::nothrow) Node(static_cast<int>(x));
    if (!root) {
        // Allocation failed; exit gracefully
        exit(1);
    }
    root->left = build(a, idx);
    root->right = build(a, idx);
    return root;
}

// Recursively prune subtrees whose all nodes are 0. According to the usual
// definition (LeetCode 814), remove subtrees that do not contain a 1.
static Node* prune(Node* root) {
    if (!root) return nullptr;
    root->left = prune(root->left);
    root->right = prune(root->right);
    if (root->val == 0 && root->left == nullptr && root->right == nullptr) {
        delete root;
        return nullptr;
    }
    return root;
}

// Output preorder including null markers (-1).
static void print_preorder(Node* root, vector<int>& out) {
    if (!root) {
        out.push_back(-1);
        return;
    }
    out.push_back(root->val);
    print_preorder(root->left, out);
    print_preorder(root->right, out);
}

static void free_tree(Node* root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    delete root;
}

int main() {
    vector<long long> a = read_sequence();
    // Remove trailing -2 if present for safety
    if (!a.empty() && a.back() == -2) a.pop_back();

    size_t idx = 0;
    Node* root = build(a, idx);
    // Prune
    root = prune(root);

    // Special case: if the entire tree is pruned, the output should be just -1
    vector<int> out;
    print_preorder(root, out);

    // Remove trailing -1s that may come from missing children? No: the problem
    // requires printing nulls as -1 in preorder of the pruned tree, so keep all.
    for (size_t i = 0; i < out.size(); ++i) {
        if (i) cout << ' ';
        cout << out[i];
    }
    cout << '\n';

    free_tree(root);
    return 0;
}

