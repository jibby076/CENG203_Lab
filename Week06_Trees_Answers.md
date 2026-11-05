# CENG203 - Lab Worksheet #6 (Trees & BSTs) - Answers

**Name:** Muhammad Jibreel Habib Adam | **Number:** 240304138 | **Lab Date:** 05.11.2026

Code: the `Tree\` folder + `Labs\Week06.cpp` in the project (the `// TODO` bodies are written separately).
Written answers are below, in order (Q1-Q10).

Trees used below:

```
        T (Q1, Q2, Q3 and T2 of Q10c)         BST (Q4-Q7)
             1                                   10
           /   \                               /    \
          2     3                             5      15
         / \     \                           / \    /  \
        4   5     6                         3   7  12  20
```

---

## Q1 - Tree Vocabulary (5 pts)

**a) Fill in the table.**

| Term | Your answer |
|---|---|
| root | **1** |
| leaves | **4, 5, 6** |
| internal nodes | **1, 2, 3** |
| parent of 5 / children of 3 | parent of 5 = **2**; children of 3 = **6** (only the right child) |
| siblings of 4 | **5** |
| level of node 6 | **2** (root is level 0) |
| depth of node 4 | **2** |
| height of node 2 | **1** (one edge down to 4 or 5) |
| height of the tree | **2** |
| degree of node 3 / degree of the tree | degree(3) = **1**; degree of the tree = **2** |
| number of edges | **5** (n - 1 = 6 - 1) |
| path from 1 to 6 | **1 - 3 - 6** |
| ancestors of 5 / descendants of 2 | ancestors of 5 = **{2, 1}**; descendants of 2 = **{4, 5}** |

**b) Full / perfect / complete / balanced / BST?**

- **Full: NO.** Node 3 has only one child (6); a full tree allows only 0 or 2 children per node.
- **Perfect: NO.** It is not full (and a perfect tree must be full with every leaf on the same level).
- **Complete: NO.** The last level is not filled from the left: node 3's *left* slot is empty while its *right* child (6) exists, so there is a gap.
- **Balanced: YES.** At node 1 the two subtrees both have height 1; at node 2 both have height 0; at node 3 the difference is `height(nullptr) - height(6) = -1 - 0 = 1`, which is within the allowed `<= 1`. Every node satisfies the rule.
- **Binary search tree: NO.** At the root, the left child **2 is greater than the root 1**, which breaks the rule "every key in the left subtree is smaller than the node". (The tree is not sorted; only the fact that 2 > 1 is enough to disprove it.)

**c) Why does a tree with n nodes always have exactly n - 1 edges?**
Every node except the root has **exactly one parent**, and every parent-child link is exactly one edge. So the number of edges equals the number of nodes that have a parent = `n - 1`. (Equivalently: a tree is connected (needs at least n - 1 edges) and acyclic (has no edge to spare), so it has exactly n - 1.)

---

## Q2 - Three Traversals (10 pts)

**Expected [Q2] output**

```
[Q2] preorder : 1 2 4 5 3 6
[Q2] inorder  : 4 2 5 1 3 6
[Q2] postorder: 4 5 2 6 3 1
[Q2] nodes = 6  leaves = 3
```

**a) Prediction before running:** above (node - left - right; left - node - right; left - right - node). It matches the run.

**b) The moment node 2 is "visited" (its `cout` line runs), in each order:**

| Order | Already returned | Still to come |
|---|---|---|
| preorder (node first) | nothing from 2's subtree | the whole left subtree (4) **and** right subtree (5) |
| inorder (node in the middle) | the whole left subtree, node 4 | the whole right subtree (node 5) |
| postorder (node last) | both children: 4 **and** 5 | nothing of 2's subtree |

**c) Frames of `preorder` on the call stack at the deepest point** (the call `preorder(nullptr)` for node 4's left child):

The path is `preorder(1) -> preorder(2) -> preorder(4) -> preorder(nullptr)`, so there are **4 frames** (the empty call is itself a frame).

General formula for a tree of height `h`: the deepest empty call sits at depth `h + 1`, so **`h + 2` frames** in total (`h + 1` if you do not count the empty call). For this tree `h = 2`, i.e. `2 + 2 = 4`.

**d) `countLeaves` and `destroy`:**

- The **nullptr test must come first** because a leaf has two null children: the test `node->left == nullptr && node->right == nullptr` dereferences `node`. If you tested for a leaf before checking `nullptr`, then when the recursion reaches an empty subtree you would dereference a `nullptr` and crash. The base case `if (node == nullptr) return 0;` guarantees `node` is real before you touch `->left` / `->right`.
- **Without the leaf test at all**, a node would just return `countLeaves(left) + countLeaves(right)`; a leaf adds 0 + 0 = 0, and every internal node sums zeros, so the whole function returns **0** for every tree.
- **`destroy` uses postorder** (left, right, node). It is the only correct order because you must free **both subtrees before the node itself**: if you delete a node first you lose the pointers to its children, so those subtrees can never be freed (memory leak) — and with preorder/inorder you would also touch freed/dangling memory.

**Try it:** moving the `cout` line **below** both recursive calls turns `preorder` into **postorder**, so the output becomes `4 5 2 6 3 1`.

---

## Q3 - Height and Level Order (10 pts)

**Expected [Q3] output**

```
[Q3] height(root) = 2  height(node 4) = 0  height(empty) = -1
[Q3] level order: 1 2 3 4 5 6
```

**a) Trace of `height(root)`** (`height(node) = 1 + max(height(left), height(right))`, empty = -1):

| Call | Left returns | Right returns | Returns |
|---|---|---|---|
| `height(4)` | -1 | -1 | **0** |
| `height(5)` | -1 | -1 | **0** |
| `height(2)` | 0 (4) | 0 (5) | **1** |
| `height(6)` | -1 | -1 | **0** |
| `height(3)` | -1 | 0 (6) | **1** |
| `height(1)` | 1 (2) | 1 (3) | **2** |

A leaf gets **0** because both of its children are `nullptr` returning `-1`, and `1 + max(-1, -1) = 1 + (-1) = 0`.

**Total calls = 13**: 6 calls on real nodes + 7 calls on `nullptr` (each of the 12 child slots that is empty; 12 child slots, 5 real children -> 7 null children).

**b) Node-counting convention** (empty = 0, leaf = 1): the **single line that changes is the base case `return -1;` -> `return 0;`**. The `[Q3]` line then prints `height(root) = 3  height(node 4) = 1  height(empty) = 0`.
**`isBalanced` still works**, because it only compares `height(left) - height(right)`; adding 1 to *every* height shifts both sides equally, so the differences (and therefore the balance result) are unchanged.

**c) Trace of `levelOrder(root)`** (push root; loop: pop+print front, push its children left->right):

| Step | Popped and printed | Pushed | Queue after the step (front -> back) |
|---|---|---|---|
| start | - | 1 | `[1]` |
| 1 | 1 | 2, 3 | `[2, 3]` |
| 2 | 2 | 4, 5 | `[3, 4, 5]` |
| 3 | 3 | 6 | `[4, 5, 6]` |
| 4 | 4 | - | `[5, 6]` |
| 5 | 5 | - | `[6]` |
| 6 | 6 | - | `[]` |

Output: **1 2 3 4 5 6**.

**d) DFS vs BFS, and why a queue:**
`preorder`, `inorder`, `postorder` are **depth-first (DFS)**; `levelOrder` is **breadth-first (BFS)**.
Level order needs a **FIFO** queue because it must finish a level (printing nodes in the order they were discovered, left to right) before it starts the next level; a FIFO queue returns the oldest waiting node first, which is exactly the discovery order. The recursive traversals need **no queue** because the **call stack** itself remembers the way back and processes a whole subtree before its sibling.
Replacing the queue by a `std::stack` and **pushing the right child first, then the left** gives the **preorder** order: `1 2 4 5 3 6`.

---

## Q4 - BST Insert (10 pts)

**Expected [Q4] output**

```
[Q4] insert(10) again = false
[Q4] inorder  : 3 5 7 10 12 15 20
[Q4] preorder : 10 5 3 7 15 12 20
[Q4] postorder: 3 7 5 12 20 15 10
```

**a) BST after inserting 10, 5, 15, 7, 12, 20, 3:**

```
              10
            /    \
           5      15
          / \    /  \
         3   7  12  20
```

`insert(7)`: compare **7 vs 10 -> 7 < 10 -> left** to node 5; compare **7 vs 5 -> 7 > 5 -> right** to an empty slot; create the node there. So **7 becomes the right child of 5** (3 comparisons + one empty-slot test).

**b) Why `inorder` prints ascending for every BST:** `inorder` = left subtree, node, right subtree. By the BST rule every key in the left subtree is smaller and every key in the right subtree is larger than the node, so recursively the whole left block is printed smaller, then the node, then the whole right block larger -> the sequence is sorted.

To rebuild the **same shape**, save the **preorder** traversal: it lists the root first, then the entire left subtree, then the entire right subtree, and re-inserting those keys in that order recreates exactly the same tree. **Not inorder**: inorder is sorted, so re-inserting sorted keys builds a degenerate chain, not the original shape.

**c) When `value == node->data` (current code, `else if (value > node->data)`):** no branch is taken, the function returns `node` unchanged, `inserted` stays `false`, so the duplicate is **rejected** and the tree is unchanged.

If `else if (value > node->data)` is changed to a **plain `else`**, an equal value goes **right**: `insert(10)` walks 10 -> right to 15 -> left to 12 -> left into an empty slot and **inserts a second 10** as the left child of 12, returning **`true`**. `inorder` then prints `3 5 7 10 10 12 15 20` (a duplicate). The BST "set" property is lost, so **`find` and `remove` become ambiguous** — there are two copies and it is undefined which one is found/removed (the left<node<right invariant is now left<=node<right).

**d) Why `insertInto` returns `TreeNode*` and why every call is `node->left = insertInto(node->left, ...)`:** the recursive call may **create a new node** at an empty slot and returns the root of the resulting subtree. The parent must **store that returned pointer** (`node->left = ...`) so the new node is actually linked into the tree; if you only called `insertInto(node->left, ...)` without assigning, the new node would be returned and immediately discarded (the tree would never contain it). `inserted` is passed as `bool&`, i.e. **by reference through every call**, so when the deepest call sets it to `true`, `insert()` sees the same variable and can return it.

---

## Q5 - Find, Min and Max (10 pts)

**Expected [Q5] output**

```
[Q5] find(7) = true  find(8) = false
[Q5] min = 3  max = 20
```

**a) Nodes visited:**

- `find(7)`: **10** (7 < 10 -> left) -> **5** (7 > 5 -> right) -> **7** (match -> true).
- `find(8)`: **10** (8 < 10 -> left) -> **5** (8 > 5 -> right) -> **7** (8 > 7 -> right) -> `nullptr` -> false.

**b) At most `h + 1` nodes** (a root-to-leaf path of `h` edges has `h + 1` nodes):

- Q4 tree (`h = 2`): at most **3** nodes.
- chain of five keys (`h = 4`): at most **5** nodes.
- balanced tree with **1 000 000** keys: `h ~ floor(log2 10^6) = 19`, so at most **20** nodes.
- Week 3 linked list, worst case: **n = 1 000 000** nodes (a linear scan, O(n)).

**c) `bool findMin(int& value) const` vs `int findMin() const`:** the `bool` lets the function **report whether the tree was empty** (false) instead of returning a key. An `int findMin() const` would have to return *some* int even for an empty tree, but there is no valid key — it would return a garbage/sentinel value the caller cannot distinguish from a real key. The course rule: **class functions report with `bool`; the caller decides what to print.**

**d) Recursive `find`:**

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

The **recursive** version uses **one stack frame per level, O(h)** extra stack; the **iterative loop** uses **O(1)** extra stack (a single `node` pointer). So the loop saves `h` frames — for a chain that is `O(n)` versus constant memory.

---

## Q6 - Shape and Balance (10 pts)

**Expected [Q6] output**

```
[Q6] height = 2  balanced = true
[Q6] chain 1..5: height = 4  balanced = false
[Q6] chain preorder: 1 2 3 4 5
```

**a) The tree built from 1, 2, 3, 4, 5:**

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

Each new key is larger than all previous ones, so it always goes **right**, producing a single right spine. It is the **linked list of Week 3** in disguise (a degenerate "vine"). `find(5)` visits all **5** nodes (1, 2, 3, 4, 5).

**b) Height difference `height(left) - height(right)` at every node:**

Q4 tree — every node gives **0** (e.g. node 10: left subtree of 5 has height 1, right subtree of 15 has height 1 -> 0). Balanced.

Chain 1..5:

| Node | height(left) | height(right) | difference |
|---|---|---|---|
| 1 | -1 | 3 | -4 |
| 2 | -1 | 2 | -3 |
| 3 | -1 | 1 | **-2** |
| 4 | -1 | 0 | -1 |
| 5 | -1 | -1 | 0 |

The **lowest (deepest) node where `|difference| <= 1` breaks is node 3** (`|-1 - 1| = 2`). That single node makes `isBalanced(root)` return false because `isBalanced` requires **every** node to be balanced: `isBalanced(3)` is false, so `isBalanced(2)` is false, so `isBalanced(1)` is false — the `false` propagates all the way up to the root.

**c) Why balance matters:** `find` costs **O(h)**. For `n = 1 000 000`:
- balanced: `h ~ 20` -> about **20** comparisons;
- chain: `h = n - 1 = 999 999` -> about **1 000 000** comparisons.
So balancing is the difference between ~20 and ~1 000 000 steps.

**Rule to insert 1..5 and get height 2:** insert the **median first, then recursively the median of each half** — i.e. the preorder of a balanced BST built from the sorted array. E.g. **3, 1, 5, 2, 4** (or `3, 2, 4, 1, 5`). General rule: *take the middle of the current sorted range as the root, then build the left half and the right half the same way.*

```
     3
    / \
   1   5
    \  /
    2 4
```
height = 2.

**d) Cost of the `isBalanced` you wrote, and a one-pass version:**
It calls `height` at every node, and each `height` walks its whole subtree. On a chain that is `n + (n-1) + ... + 1 = n(n+1)/2 =` **O(n^2)**. A one-pass helper returns the height, or a sentinel `-2` when a subtree is unbalanced:

```cpp
static int checkBalance(const TreeNode* node)
{
    if (node == nullptr) return -1;
    int lh = checkBalance(node->left);
    if (lh == -2) return -2;
    int rh = checkBalance(node->right);
    if (rh == -2) return -2;
    if (lh - rh > 1 || rh - lh > 1) return -2;   // unbalanced
    return 1 + (lh > rh ? lh : rh);
}

bool isBalanced(const TreeNode* node) { return checkBalance(node) != -2; }
```
This visits every node once -> **O(n)**.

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

**a) The tree after each removal:**

After `remove(3)` (leaf) and `remove(5)` (one child `7` takes its place):

```
        10
       /  \
      5    15
       \   / \
        7 12 20
```
then
```
        10
       /  \
      7    15
          /  \
         12  20
```

After `remove(10)` (two children — successor `12` moves up):

```
        12
       /  \
      7    15
             \
              20
```

**b) For `remove(10)`:** the **inorder successor** is the **smallest key in the right subtree** = the **leftmost** node of the right subtree: go right to 15, then left to **12**. Copying 12 into the root keeps the BST property because 12 is the smallest key greater than 10, so it is still greater than everything in the left subtree (7) and smaller than everything left in the right subtree (15, 20).
**The predecessor could be used instead** — the largest key in the left subtree (here 7); copying it up and removing it from the left subtree is symmetric and also valid.

**c) Why the recursive `removeFrom` on the right subtree can never hit the two-children case again:** the successor is the **leftmost** node, so it has **no left child**; it can only be a leaf or have a single (right) child. So when the second `removeFrom` finds it, it takes the leaf/one-child branch only. Consequently `remove` costs **O(h)**: one descent to find the node plus one descent to reach (and remove) the successor.

**d) Trace of `remove(5)`** (on the tree after `remove(3)`):

```
removeFrom(10, 5):
  5 < 10  ->  node->left = removeFrom(5, 5)
      removeFrom(5, 5): 5 == 5, node has one child (right = 7, left = null)
        child = 7; delete node 5; return 7
      removed = true
  10->left = 7;  return 10
```

So node **5 is deleted**, **7 is returned** to node 10 and becomes its left child. Result: `10` with left `7` and right `15(12,20)`.

The function ends with **`return node;`** because it must return the (possibly unchanged) root of the subtree it was given so the parent can relink it. `return nullptr;` would **unlink and lose the whole subtree** every time a branch is not the removed node — e.g. descending left to remove something would return `nullptr` and disconnect the entire left subtree (leaking all its nodes).

**Try it:**
Final tree after the run is `12 / (7, 15(20))`. `remove(15)` is the **one-child case** (15 has only the right child 20) -> 20 takes its place; `inorder` prints `7 12 20`. Then `remove(12)` is the **two-children case** (children 7 and 20); successor of 12 is **20** -> 20 moves to the root, 7 stays left; `inorder` prints `7 20`.

---

## Q8 - Expression Tree from Postfix (10 pts)

**Expected [Q8] output**

```
[Q8] prefix : * + 3 4 - 5 2
[Q8] postfix: 3 4 + 5 2 - *
```

**a) Why `data` is `std::string` and not `int`:** a node is either a **number or an operator** (`+ - * /`), and an operator cannot be stored as an `int`. Using `string` for every token lets numbers and operators share one node type; the numeric value is converted only when needed (`stod`) during evaluation. It also handles multi-digit numbers.

**b) Why build from postfix and not infix:** in postfix every operator comes **after** its two operands, so whenever an operator is read both operand subtrees are already finished on the stack — building is one left-to-right pass with a stack. For infix you would have to handle **operator precedence, associativity and parentheses** (a real parser / shunting-yard), or find the lowest-precedence operator recursively — much more complex and error-prone.

**c) Why the first pop is the right child:** postfix lists the **left** operand before the **right**, so the **right** operand is on top of the stack. For `5 2 -`: push 5, push 2; read `-` -> first pop = **2** (right), second pop = **5** (left) -> `5 - 2 = 3`. Popping the other way would build `2 - 5 = -3` (wrong).

**d) Trace of `buildFromPostfix("3 4 + 5 2 - *")`:**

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

**e) Why preorder prints prefix and postorder prints postfix:** preorder visits the **node (operator) before** its children, so every operator is printed before its operands -> **prefix (Polish)**. Postorder visits the **children before** the node, so every operator is printed after its operands -> **postfix (reverse Polish)**. `printPrefix`/`printPostfix` *are* the preorder/postorder traversals of Q2 — the only difference is that `node->data` is a `string` (operator or number) instead of an `int`.

---

## Q9 - Infix with Parentheses and Evaluation (10 pts)

**Expected [Q9] output**

```
[Q9] infix  : ((3 + 4) * (5 - 2))
[Q9] value  = 21
[Q9] infix  : (8 / (2 - 2))
[Q9] Error: Division by zero
```

**a) Why parentheses are needed:** the tree stores the **structure** (the evaluation order), but a plain inorder print throws that structure away and produces the flat `3 + 4 * 5`. With the precedence rules a reader computes `3 + (4 * 5) = 23`, while the tree actually means `(3 + 4) * 5 = 35`. Adding `(` `)` around every operator node forces the text to reproduce the tree order, so the reader computes exactly what the tree means.

**b) `evaluate` is a postorder traversal** (left, right, node): it evaluates both children first, then applies the operator. It works on the **tree**, not on the written form, so the *same* tree is evaluated identically whether you print it as prefix, infix or postfix. There is no "preorder evaluation" because **an operator cannot be applied before its operands are known** — the operands must come first, which is exactly postorder.

**c) Why `evaluate` throws:** returning `0` would silently produce a plausible-looking but **wrong** number; printing inside the function mixes I/O into the logic and leaves the caller no way to react. A `throw std::runtime_error(...)` propagates the problem to the caller, which can `catch` it and decide what to print. When the `throw` happens inside the `/` node, **stack unwinding** destroys every `evaluate` frame between the throw and the `catch` in `runWeek06`, and control jumps straight to the `catch` block. That is why `[Q9] value = ` is never printed for the second tree: the statement `cout << "[Q9] value = " << value;` is **never reached** — the exception leaves `evaluate` (and the statement) before it can run.

**d) `buildFromPostfix` with bad input:**
- `"3 +"`: push `3`; then `+` needs **two** operands, but after popping `3` (as the right child) the stack is **empty** and the second `pop` is on an empty stack -> **undefined behaviour / crash**, and the tree is malformed.
- `"3 4"`: two nodes are pushed but the input ends with **two** nodes on the stack; the code returns `st.top()` (4) and **silently discards** the `3` -> wrong result plus a leaked node.
- Checks to add: when reading an **operator**, require `st.size() >= 2`; at the **end**, require `st.size() == 1` (and everything we popped must be `nullptr`/cleaned otherwise). On failure throw or return `nullptr`.

**Try it:** `3 4 5 * +` -> infix `(3 + (4 * 5))`, value **23**; `3 4 + 5 *` -> infix `((3 + 4) * 5)`, value **35**.

---

## Q10 - Putting It Together (15 pts)

**a) Rebuild the tree from inorder `4 2 5 1 3 6` and preorder `1 2 4 5 3 6`:**

Method: the **first element of preorder is the root**; **find it in inorder** to split the keys into the left and right subtrees; the **sizes** of those two groups tell you how many of the remaining preorder elements belong to each side; recurse.

1. Root = **1**. Inorder split: left `[4 2 5]`, right `[3 6]`. Preorder left = next **3** elements `[2 4 5]`, right = `[3 6]`.
2. Left subtree: root = **2**; inorder `[4 2 5]` -> left `[4]`, right `[5]`; preorder `[2 4 5]` -> left `[4]`, right `[5]`. So 4 and 5 are leaves.
3. Right subtree: root = **3**; inorder `[3 6]` -> left `[]`, right `[6]`; preorder `[3 6]` -> left `[]`, right `[6]`. So 6 is the right child of 3.

```
        1
       / \
      2   3
     / \   \
    4   5   6
```

**Preorder + postorder alone are NOT enough.** They do not fix *which side* a lone child is on: e.g. a root `a` with one child `b` gives preorder `a b` and postorder `b a` whether `b` is the left or the right child. Inorder (together with preorder or postorder) is what determines the tree uniquely. (Exception: a **full** binary tree, where every internal node has two children, is fixed by preorder+postorder.)

**b) Binary tree vs Binary search tree:**

| | Binary tree (BT) | Binary search tree (BST) |
|---|---|---|
| Rule for the keys | **no ordering rule** — any key may be anywhere | at every node: **left subtree < node < right subtree** |
| Inorder traversal prints | the keys in **no particular order** (just left-node-right) | the keys in **ascending (sorted) order** |
| Searching a key | must check nodes — **O(n)** | walk one path — **O(h)**, i.e. **O(log n)** when balanced |
| Shape is decided by | the build/insertion order (any shape is legal) | the insertion order, subject to the ordering rule |
| Example this week | the hand-built Q2 tree | the Q4 BST |

**c) Classify the four trees:**

| Tree | Full? | Perfect? | Complete? | Balanced? | Height |
|---|---|---|---|---|---|
| **T1** | Yes | Yes | Yes | Yes | **2** |
| **T2** | No (node 3 has 1 child) | No | No (gap: 3's left empty, right = 6) | Yes | **2** |
| **T3** | No (nodes with 1 child) | No | No (level 1 only has a right child) | No (node 1: -1 vs 3) | **4** |
| **T4** | No (node 3 has 1 child) | No | Yes (last level filled left→right) | Yes | **2** |

**d) File-system traversals:**

1. **Print the folder tree with one indentation step per level** -> **level order (BFS)** (or a preorder DFS that carries the depth); BFS naturally handles one level at a time, so `depth` = indentation.
2. **Compute the size of every folder from its files and subfolders** -> **postorder** (children/subfolders before the parent), the same reason `destroy` frees children first.
3. **Print BST keys in ascending order** -> **inorder**.
4. **Find the node closest to the root that satisfies a condition** -> **level order (BFS)**: the first node found is guaranteed to be the shallowest (closest to the root).

**e) Commit and push (Week 6 - trees). Repository URL:**

`https://github.com/jibby076/CENG203_Lab`
