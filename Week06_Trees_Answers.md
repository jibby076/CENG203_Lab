# CENG203 - Lab Worksheet #6 (Trees & BSTs) - Answers

**Name:** Muhammad Jibreel Habib Adam | **Number:** 240304138 | **Lab Date:** 05.11.2026

I wrote the code in the `Tree\` folder and in `Labs\Week06.cpp`, built the project, and ran option 6. The output matched the expected lines for Q2-Q9. My written answers are below.

Tree used in Q1, Q2, Q3 and Q10c (T2):

```
        1
      /   \
     2     3
    / \     \
   4   5     6
```

BST used in Q4-Q7:

```
        10
      /    \
     5      15
    / \    /  \
   3   7  12  20
```

---

## Q1 - Tree Vocabulary (5 pts)

**a) Table**

| Term | Answer |
|---|---|
| root | 1 |
| leaves | 4, 5, 6 |
| internal nodes | 1, 2, 3 |
| parent of 5 / children of 3 | parent of 5 = 2; children of 3 = 6 (only the right child) |
| siblings of 4 | 5 |
| level of node 6 | 2 (root is level 0) |
| depth of node 4 | 2 |
| height of node 2 | 1 (one edge down to 4 or 5) |
| height of the tree | 2 |
| degree of node 3 / degree of the tree | degree(3) = 1; degree of the tree = 2 |
| number of edges | 5 (n - 1 = 6 - 1) |
| path from 1 to 6 | 1 - 3 - 6 |
| ancestors of 5 / descendants of 2 | ancestors of 5 = {2, 1}; descendants of 2 = {4, 5} |

**b) Full / perfect / complete / balanced / BST?**

- Full: no. Node 3 has only one child (6), and a full tree allows only 0 or 2 children per node.
- Perfect: no. It is not full, and a perfect tree also needs every leaf on the same level.
- Complete: no. Node 3 has a right child (6) but no left child, so the last level is not filled from the left.
- Balanced: yes. At node 1 both subtrees have height 1, at node 2 both have height 0, and at node 3 the difference is `|-1 - 0| = 1`, which is allowed. Every node satisfies the rule.
- Binary search tree: no. The left child of the root is 2, which is greater than the root 1, so the left-subtree rule is already broken.

**c) Why a tree with n nodes has exactly n - 1 edges**

Every node except the root has exactly one parent, and each parent-child link is one edge. So the number of edges is the number of nodes that have a parent, which is n - 1. Another way to see it: a connected tree needs at least n - 1 edges, and one more edge would create a cycle, so it has exactly n - 1.

---

## Q2 - Three Traversals (10 pts)

**Expected [Q2] output**

```
[Q2] preorder : 1 2 4 5 3 6
[Q2] inorder  : 4 2 5 1 3 6
[Q2] postorder: 4 5 2 6 3 1
[Q2] nodes = 6  leaves = 3
```

**a) Prediction before running**

I predicted `1 2 4 5 3 6` for preorder, `4 2 5 1 3 6` for inorder and `4 5 2 6 3 1` for postorder. After running, the output was the same.

**b) The moment node 2 is visited**

| Order | Already returned | Still to come |
|---|---|---|
| preorder (node first) | nothing from 2's subtree | the whole left subtree (4) and right subtree (5) |
| inorder (node in the middle) | the whole left subtree, node 4 | the whole right subtree (node 5) |
| postorder (node last) | both children: 4 and 5 | nothing of 2's subtree |

**c) Frames of `preorder` at the deepest point**

At the moment `preorder(nullptr)` is called for node 4's left child, the stack has four frames: `preorder(1)`, `preorder(2)`, `preorder(4)`, `preorder(nullptr)`. The root is depth 0, so the empty call is at depth 3.

For a tree of height h, the deepest empty call is at depth h + 1, so there are h + 2 frames in total (h + 1 if you do not count the empty call). Here h = 2, so 2 + 2 = 4.

**d) `countLeaves` and `destroy`**

The nullptr test has to come first because the leaf test reads `node->left` and `node->right`. When the recursion reaches an empty subtree, `node` is nullptr, so testing for a leaf first would dereference it and crash. The base case makes sure `node` is real before we touch its children.

Without the leaf test at all, a leaf returns `0 + 0 = 0`, and every internal node just adds up zeros, so the function returns 0 for every tree.

`destroy` uses postorder (left, right, node). Both subtrees must be freed before the node, because deleting the node first would lose the pointers to its children and those subtrees could never be freed. Preorder or inorder would also touch memory after it was freed.

**Try it:** moving the `cout` below both recursive calls makes `preorder` behave like postorder, so the output becomes `4 5 2 6 3 1`.

---

## Q3 - Height and Level Order (10 pts)

**Expected [Q3] output**

```
[Q3] height(root) = 2  height(node 4) = 0  height(empty) = -1
[Q3] level order: 1 2 3 4 5 6
```

**a) Trace of `height(root)`**

| Call | Left returns | Right returns | Returns |
|---|---|---|---|
| `height(4)` | -1 | -1 | 0 |
| `height(5)` | -1 | -1 | 0 |
| `height(2)` | 0 (4) | 0 (5) | 1 |
| `height(6)` | -1 | -1 | 0 |
| `height(3)` | -1 | 0 (6) | 1 |
| `height(1)` | 1 (2) | 1 (3) | 2 |

A leaf returns 0 because its two children are nullptr, so `1 + max(-1, -1) = 1 + (-1) = 0`.

Total calls: 13. There are 6 calls on real nodes and 7 on nullptr. The tree has 12 child slots, 5 of them hold real children, so 7 are empty.

**b) Node-counting convention**

The only line that changes is the base case, `return -1;` becomes `return 0;`. The `[Q3]` line then prints `height(root) = 3  height(node 4) = 1  height(empty) = 0`.

`isBalanced` still works. It compares `height(left) - height(right)`, and adding 1 to every height shifts both sides equally, so the differences do not change.

**c) Trace of `levelOrder(root)`**

| Step | Popped and printed | Pushed | Queue after the step (front -> back) |
|---|---|---|---|
| start | - | 1 | `[1]` |
| 1 | 1 | 2, 3 | `[2, 3]` |
| 2 | 2 | 4, 5 | `[3, 4, 5]` |
| 3 | 3 | 6 | `[4, 5, 6]` |
| 4 | 4 | - | `[5, 6]` |
| 5 | 5 | - | `[6]` |
| 6 | 6 | - | `[]` |

Output: `1 2 3 4 5 6`.

**d) DFS vs BFS, and the queue**

`preorder`, `inorder` and `postorder` are depth-first. `levelOrder` is breadth-first. Level order needs a FIFO queue because it has to finish one level before starting the next, and a queue returns the nodes in the order they were discovered, left to right. The recursive traversals do not need a queue because the call stack remembers the way back and finishes a subtree before its sibling.

If you replace the queue with a stack and push the right child before the left, the output is preorder: `1 2 4 5 3 6`.

---

## Q4 - BST Insert (10 pts)

**Expected [Q4] output**

```
[Q4] insert(10) again = false
[Q4] inorder  : 3 5 7 10 12 15 20
[Q4] preorder : 10 5 3 7 15 12 20
[Q4] postorder: 3 7 5 12 20 15 10
```

**a) BST after the seven insertions**

```
              10
            /    \
           5      15
          / \    /  \
         3   7  12  20
```

For `insert(7)`: compare 7 with 10 (7 < 10, go left), then compare 7 with 5 (7 > 5, go right). The right child of 5 is empty, so 7 is created there. That is two comparisons plus the empty-slot test.

**b) Inorder and saving the shape**

Inorder visits the left subtree, then the node, then the right subtree. By the BST rule every key on the left is smaller and every key on the right is larger, so the left block comes out sorted, then the node, then the right block. Doing this at every node gives the whole sequence in ascending order.

To rebuild the same shape I would save the preorder. It puts the root first, then the whole left subtree, then the whole right subtree, so re-inserting the keys in that order recreates the tree. Inorder is sorted, so re-inserting it would build a chain instead.

**c) Equal values**

In the current code, when `value == node->data` neither branch runs, so the function returns `node` unchanged and `inserted` stays false. The duplicate is rejected.

If `else if (value > node->data)` is changed to a plain `else`, an equal value goes right. `insert(10)` then goes 10 -> 15 -> 12 -> empty left slot and adds a second 10 as the left child of 12, and returns true. Inorder prints `3 5 7 10 10 12 15 20`. Now there are two copies of 10, so `find` and `remove` are ambiguous.

**d) Why `insertInto` returns a pointer**

`insertInto` returns a `TreeNode*` because it may create a new node at an empty slot, and the parent has to store that pointer. Writing `node->left = insertInto(node->left, ...)` puts the returned subtree back into the tree. If the call were not assigned, the new node would be returned and then lost.

`inserted` is a `bool&`, so the deepest call sets the same variable that `insert()` checks.

---

## Q5 - Find, Min and Max (10 pts)

**Expected [Q5] output**

```
[Q5] find(7) = true  find(8) = false
[Q5] min = 3  max = 20
```

**a) Nodes visited**

- `find(7)`: 10 (7 < 10, left), 5 (7 > 5, right), 7 (match, true).
- `find(8)`: 10 (8 < 10, left), 5 (8 > 5, right), 7 (8 > 7, right), then nullptr (false).

**b) How many nodes `find` visits**

At most h + 1 nodes, because a path of h edges has h + 1 nodes.

- Q4 tree (h = 2): at most 3.
- Chain of five keys (h = 4): at most 5.
- Balanced tree with 1,000,000 keys: h = floor(log2 1,000,000) = 19, so at most 20.
- Week 3 linked list: worst case all n = 1,000,000 nodes.

**c) Why `bool findMin(int& value) const`**

The bool lets the function say whether the tree was empty. An `int findMin() const` would have to return an int even for an empty tree, and there is no valid key to return. It would return some garbage or sentinel value that the caller could not tell apart from a real key.

**d) Recursive `find`**

```cpp
static bool findIn(const TreeNode* node, int value)
{
    if (node == nullptr)      return false;
    if (value == node->data)  return true;
    if (value < node->data)   return findIn(node->left,  value);
    else                      return findIn(node->right, value);
}

bool BST::find(int value) const { return findIn(root, value); }
```

The recursive version uses one stack frame per level, so O(h) extra memory. The loop uses O(1) extra memory, just the current pointer. For a chain that is the difference between O(n) stack frames and constant memory.

---

## Q6 - Shape and Balance (10 pts)

**Expected [Q6] output**

```
[Q6] height = 2  balanced = true
[Q6] chain 1..5: height = 4  balanced = false
[Q6] chain preorder: 1 2 3 4 5
```

**a) The tree built from 1, 2, 3, 4, 5**

```
1
 \
  2
   \
    3
     \
      4
       \
        5
```

Every new key is bigger than the previous ones, so it always goes right. The result is a single right spine, which is the Week 3 linked list in disguise. `find(5)` visits 1, 2, 3, 4 and 5, so all five nodes.

**b) Height differences**

In the Q4 tree every node has difference 0. For example, at node 10 the left subtree has height 1 and the right subtree has height 1.

The chain is different:

| Node | height(left) | height(right) | difference |
|---|---|---|---|
| 1 | -1 | 3 | -4 |
| 2 | -1 | 2 | -3 |
| 3 | -1 | 1 | -2 |
| 4 | -1 | 0 | -1 |
| 5 | -1 | -1 | 0 |

The deepest node where the rule breaks is node 3, with `|-1 - 1| = 2`. Since `isBalanced(3)` is false, `isBalanced(2)` is false, and so is `isBalanced(1)`. The false value propagates up to the root.

**c) Why balance matters**

`find` costs O(h). With 1,000,000 keys, a balanced tree has h around 20, so about 20 comparisons. A chain has h = 999,999, so about 1,000,000 comparisons.

To get height 2 from the keys 1..5, insert the median first and then do the same for each half. One order is 3, 1, 5, 2, 4; another is 3, 2, 4, 1, 5. The general rule is: take the middle of the sorted range as the root, then build the left and right halves the same way.

```
     3
    / \
   1   5
    \  /
    2 4
```

Height = 2.

**d) Cost of my `isBalanced`, and a one-pass version**

My `isBalanced` calls `height` at every node, and each `height` call walks the whole subtree. On a chain the cost is `n + (n-1) + ... + 1 = n(n+1)/2`, which is O(n^2).

To do it in one pass, let the helper return the height, or -2 if the subtree is unbalanced:

```cpp
static int checkBalance(const TreeNode* node)
{
    if (node == nullptr) return -1;
    int lh = checkBalance(node->left);
    if (lh == -2) return -2;
    int rh = checkBalance(node->right);
    if (rh == -2) return -2;
    if (lh - rh > 1 || rh - lh > 1) return -2;
    return 1 + (lh > rh ? lh : rh);
}

bool isBalanced(const TreeNode* node) { return checkBalance(node) != -2; }
```

This visits each node once, so O(n).

---

## Q7 - Remove: Three Cases (10 pts)

**Expected [Q7] output**

```
[Q7] remove(3) leaf       : 5 7 10 12 15 20
[Q7] remove(5) one child  : 7 10 12 15 20
[Q7] remove(10) two kids  : 7 12 15 20
[Q7] preorder now: 12 7 15 20
[Q7] remove(99) = false
```

**a) Tree after each removal**

After `remove(3)`:

```
        10
       /  \
      5    15
       \   / \
        7 12 20
```

After `remove(5)`:

```
        10
       /  \
      7    15
           /  \
          12  20
```

After `remove(10)`:

```
        12
       /  \
      7    15
              \
               20
```

**b) `remove(10)`**

The inorder successor is the smallest key in the right subtree, which is the leftmost node there: go right to 15, then left to 12. Copying 12 into the root keeps the BST property because 12 is the smallest key greater than 10. It is still greater than everything in the left subtree (7) and smaller than the rest of the right subtree (15 and 20).

The predecessor could be used instead. The largest key in the left subtree is 7, and copying it up and deleting it from the left is symmetric.

**c) Why the second `removeFrom` cannot hit two children**

The successor is the leftmost node, so it has no left child. It can only be a leaf or have a right child, so the second `removeFrom` call takes the leaf or one-child branch and never the two-children branch. `remove` therefore costs O(h): one descent to find the node and one descent to find and remove the successor.

**d) Trace of `remove(5)`**

```
removeFrom(10, 5):
  5 < 10  ->  node->left = removeFrom(5, 5)
      removeFrom(5, 5): 5 == 5, one child (right = 7, left = null)
        child = 7; delete node 5; return 7
      removed = true
  10->left = 7;  return 10
```

Node 5 is deleted and 7 is returned to node 10, so 7 becomes the left child of 10. The result is 10 with left 7 and right 15(12, 20).

The function ends with `return node;` because it has to return the root of the subtree it was given, even when nothing was removed. `remove()` assigns that return value to `root`, and a parent assigns it to its child pointer. If the function returned nullptr, a call that did not remove anything would disconnect the whole subtree it was called on. Since `remove()` does `root = removeFrom(root, ...)`, returning nullptr would even lose the entire tree.

**Try it:** after the run the tree is 12 with children 7 and 15, and 15 has the right child 20. `remove(15)` is the one-child case (15 has only the right child 20), so 20 takes its place and inorder prints `7 12 20`. Then `remove(12)` is the two-children case (children 7 and 20). Its successor is 20, so 20 moves to the root and 7 stays on the left. Inorder prints `7 20`.

---

## Q8 - Expression Tree from Postfix (10 pts)

**Expected [Q8] output**

```
[Q8] prefix : * + 3 4 - 5 2
[Q8] postfix: 3 4 + 5 2 - *
```

**a) Why `data` is a `std::string`**

A node can be either a number or an operator, and an operator cannot be stored as an int. Using a string for every token lets both kinds share the same node type. The number is converted with `stod` only when evaluating, and multi-digit numbers work too.

**b) Why build from postfix**

In postfix every operator comes after its two operands, so when an operator is read both operand subtrees are already finished on the stack. That makes the build a single left-to-right pass. For infix the builder would have to deal with operator precedence, associativity and parentheses, which needs a real parser or the shunting-yard algorithm.

**c) Why the first pop is the right child**

Postfix writes the left operand before the right operand, so the right operand is the one on top of the stack. For `5 2 -`, push 5, push 2, then read `-`. The first pop is 2 (right child) and the second is 5 (left child), so the node is `5 - 2 = 3`. Popping the other way would give `2 - 5 = -3`.

**d) Trace of `buildFromPostfix("3 4 + 5 2 - *")`**

| Token | Action | Stack after (bottom -> top) |
|---|---|---|
| 3 | create "3", push | `[3]` |
| 4 | create "4", push | `[3, 4]` |
| + | pop 4 (right), pop 3 (left), make `+`, push | `[(3 + 4)]` |
| 5 | create "5", push | `[(3 + 4), 5]` |
| 2 | create "2", push | `[(3 + 4), 5, 2]` |
| - | pop 2 (right), pop 5 (left), make `-`, push | `[(3 + 4), (5 - 2)]` |
| * | pop `(5 - 2)` (right), pop `(3 + 4)` (left), make `*`, push | `[((3 + 4) * (5 - 2))]` |

The single node left on the stack is the root `((3 + 4) * (5 - 2))`.

**e) Prefix and postfix**

Preorder prints the node before its children, so every operator comes before its operands, which is prefix notation. Postorder prints the children before the node, so every operator comes after its operands, which is postfix notation. `printPrefix` and `printPostfix` are the same as the preorder and postorder traversals from Q2. The only difference is that `data` is a string instead of an int.

---

## Q9 - Infix with Parentheses and Evaluation (10 pts)

**Expected [Q9] output**

```
[Q9] infix  : ((3 + 4) * (5 - 2))
[Q9] value  = 21
[Q9] infix  : (8 / (2 - 2))
[Q9] Error: Division by zero
```

**a) Why parentheses are needed**

The tree stores the order in its shape, but a plain inorder print turns it into a flat expression and loses that shape. For the tree `(3 + 4) * 5`, a plain inorder print gives `3 + 4 * 5`. A reader using precedence would compute `3 + (4 * 5) = 23`, but the tree means `(3 + 4) * 5 = 35`. The parentheses force the printed form to match the tree.

**b) Which traversal `evaluate` is**

`evaluate` is a postorder traversal: it evaluates the left and right children first and then applies the operator. It works on the tree, not on the printed form, so the same function works for the prefix, infix and postfix versions of the same tree. There is no preorder evaluation because an operator cannot be applied before its operands are known.

**c) Why `evaluate` throws**

Returning 0 would produce a wrong answer that looks valid, and printing inside the function would mix I/O into the logic and give the caller no way to react. `throw std::runtime_error` passes the problem to the caller, which can catch it.

When the throw happens inside the `/` node, stack unwinding destroys all the `evaluate` frames between the throw and the `catch` in `runWeek06`, and control jumps to the catch block. The line `cout << "[Q9] value = " << value;` never runs for the second tree because its argument `evaluate(bad)` throws before anything is printed.

**d) Bad input**

For `"3 +"`: 3 is pushed, then `+` is read. It pops 3 as the right child, but the stack is now empty, so the second pop is undefined behaviour (usually a crash) and the tree is malformed.

For `"3 4"`: both numbers are pushed, the input ends, and the function returns `st.top()`, which is 4. The 3 is silently dropped, so the result is wrong and the node leaks.

I would add a check when reading an operator that `st.size() >= 2`, and a check at the end that `st.size() == 1`. If a check fails, return nullptr or throw.

**Try it:** `3 4 5 * +` gives infix `(3 + (4 * 5))` and value 23. `3 4 + 5 *` gives infix `((3 + 4) * 5)` and value 35.

---

## Q10 - Putting It Together (15 pts)

**a) Rebuild the tree from inorder `4 2 5 1 3 6` and preorder `1 2 4 5 3 6`**

The first element of preorder is the root. Find it in inorder to split the keys into left and right subtrees. The sizes of those groups tell you how many of the remaining preorder elements belong to each side, then repeat.

1. Root = 1. Inorder split: left `[4 2 5]`, right `[3 6]`. Preorder left = next 3 elements `[2 4 5]`, right = `[3 6]`.
2. Left subtree: root = 2; inorder `[4 2 5]` -> left `[4]`, right `[5]`; preorder `[2 4 5]` -> left `[4]`, right `[5]`. So 4 and 5 are leaves.
3. Right subtree: root = 3; inorder `[3 6]` -> left `[]`, right `[6]`; preorder `[3 6]` -> left `[]`, right `[6]`. So 6 is the right child of 3.

```
        1
       / \
      2   3
     / \   \
    4   5   6
```

Preorder and postorder alone are not enough. A root `a` with a single child `b` gives preorder `a b` and postorder `b a` whether `b` is the left or the right child. Inorder is what tells us which side the child is on.

The exception is a full binary tree, where every internal node has two children; there preorder and postorder do determine the tree.

**b) Binary tree vs binary search tree**

| | Binary tree (BT) | Binary search tree (BST) |
|---|---|---|
| Rule for the keys | no ordering rule, any key may be anywhere | at every node: left subtree < node < right subtree |
| Inorder traversal prints | the keys in no particular order (just left-node-right) | the keys in ascending order |
| Searching a key | must check nodes, O(n) | walk one path, O(h), which is O(log n) when balanced |
| Shape is decided by | the build or insertion order (any shape is legal) | the insertion order, subject to the ordering rule |
| Example this week | the hand-built Q2 tree | the Q4 BST |

**c) Classify the four trees**

| Tree | Full? | Perfect? | Complete? | Balanced? | Height |
|---|---|---|---|---|---|
| T1 | Yes | Yes | Yes | Yes | 2 |
| T2 | No (node 3 has 1 child) | No | No (gap: 3's left is empty, right is 6) | Yes | 2 |
| T3 | No (nodes with 1 child) | No | No (level 1 only has a right child) | No (node 1: -1 vs 3) | 4 |
| T4 | No (node 3 has 1 child) | No | Yes (last level filled left to right) | Yes | 2 |

**d) File-system traversals**

1. Print the folder tree with one indentation step per level: level order (BFS), or a preorder DFS that carries the depth. BFS handles one level at a time, so the depth gives the indentation.
2. Compute the size of every folder from its files and subfolders: postorder, because the children and subfolders must be done before the parent. This is the same reason `destroy` frees children first.
3. Print BST keys in ascending order: inorder.
4. Find the node closest to the root that satisfies a condition: level order (BFS), because the first node found is the shallowest.

**e) Repository**

`https://github.com/jibby076/CENG203_Lab`
