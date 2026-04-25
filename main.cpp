#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v): val(v), next(nullptr) {}
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if(!(cin >> n >> m)) return 0;
    if(n <= 0 || m <= 0) return 0;

    // build single circular linked list 1..n
    Node* head = new Node(1);
    Node* prev = head;
    for(int i = 2; i <= n; ++i){
        prev->next = new Node(i);
        prev = prev->next;
    }
    prev->next = head; // make circular

    // We will simulate eliminations. Maintain pointer 'cur' as current node (counting starts from it)
    // and 'pre' as the node before cur to facilitate deletion in O(1).
    Node* pre = prev; // node before head in the circle
    Node* cur = head;

    // For each elimination, advance m-1 steps to land on the m-th node (cur)
    // then remove cur and continue from next node.
    // Complexity O(n*m) worst-case, but n<=3000, acceptable.
    for(int remaining = n; remaining >= 1; --remaining){
        int steps = (m - 1) % remaining; // advance steps times from current to reach the m-th
        while(steps--) {
            pre = cur;
            cur = cur->next;
        }
        // cur now is the m-th node to eliminate
        cout << cur->val << '\n';
        pre->next = cur->next;
        Node* to_del = cur;
        cur = cur->next; // next starting point
        delete to_del; // free memory
    }

    return 0;
}
