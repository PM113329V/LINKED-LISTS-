#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *next;

    Node(int val)
    {
        data = val;
        next = NULL;
    }
    // ~Node()
    // {
    //    // cout<<"~node for data "<<data<<endl;;
    //     if (next != NULL)
    //     {
    //         delete next;
    //         next = NULL;
    //     }
    // }
};

class List
{
public:
    Node *head;
    Node *tail;

    List()
    {
        head = NULL;
        tail = NULL;
    }
    // ~List()
    //  {
    //    // cout<<"~list"<<endl;
    //      if (head != NULL)
    //      {
    //         delete head;
    //         head = NULL;
    //      }
    //  }

    void push_front(int val)
    {
        Node *newNode = new Node(val); // dynamic
        if (head == NULL)
        {
            head = tail = newNode;
        }
        else
        {
            newNode->next = head;
            head = newNode;
        }
    }

    void push_back(int val)
    {
        Node *newNode = new Node(val);

        if (head == NULL)
        {
            head = tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void insert(int val, int pos)
    {
        Node *newNode = new Node(val);
        int count = 0;
        Node *s;

        s = head;

        while (count != pos - 1)
        {
            s = s->next;
            if (s == NULL)
            {
                cout << "invalid";
                return;
            }
            count++;
        }

        newNode->next = s->next;
        s->next = newNode;
    }

    void pop_front()
    {
        if (head == NULL)
            cout << "LL is empty ";
        Node *temp;
        temp = head;

        head = head->next;
        temp->next = NULL;
        delete temp;
    }
    void pop_back()
    {
        Node *temp = head;

        while (temp->next != tail) // or while(temp->next->next != NULL) if tail not given
        {
            temp = temp->next;
        }
        // backward travel is not possible in LL
        tail = temp;
        tail->next = NULL;
        temp = temp->next;
        delete temp;
    }

    int searchItr(int key)
    {
        Node *traverse = head;
        int pos = 0;
        while (traverse != tail->next)
        {
            if (traverse->data == key)
                return pos;
            else
            {
                pos++;
                traverse = traverse->next;
            }
        }
        return -1;
    }
    int helper(int key, Node *temp)
    {

        if (temp == NULL)
            return -1;
        if (temp->data == key)
            return 0;

        int idx = helper(key, temp->next);

        if (idx == -1)
            return -1;

        return idx + 1;
    }
    int searchRec(int key)
    {
        Node *temp = head;

        return helper(key, temp);
    }

    void print()
    {
        Node *h;
        h = head;
        while (h != NULL)
        {
            cout << h->data << "->";
            h = h->next;
        }
        cout << "NULL";
    }

    Node *reverse(Node *head)
    {
        Node *pre = NULL;
        Node *curr = head;
        Node *next;

        while (curr != NULL)
        {
            next = curr->next;
            curr->next = pre;
            pre = curr;
            curr = next;
        }

        return pre;
    }

    int getSize()
    {
        int size = 0;
        Node *temp = head;
        while (temp != NULL)
        {
            size++;
            temp = temp->next;
        }

        return size;
    }
    void RemoveNthLast(int n)
    {

        int size = getSize();
        int pos = size - n;
        int count = 0;
        Node *temp = head;

        while (count != pos - 1)
        {
            count++;
            temp = temp->next;
        }

        Node *c = temp->next->next;
        temp->next = c;
    }
    bool isCycle(Node *head)
    {
        Node *slow = head;
        Node *fast = head;

        while (fast != NULL && fast->next != NULL)
        {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast)
            {
                cout << "cycle exist" << endl;
                return true;
            }
        }
        cout << "cycle not exist " << endl;
        return false;
    }

    void removeCycle(Node *head)
    {
        Node *i = head->next;
        Node *j;
        while (i != NULL)
        {
            j = head;
            while (j != i)
            {
                if (i->next == j)
                {
                    i->next = NULL;
                    break;
                }
                j = j->next;
            }
            i = i->next;
        }
    }

    void removeCycle2(Node *head)
    {
        // cycle detect
        Node *slow = head;
        Node *fast = head;
        bool isCycle = false;
        while (fast != NULL && fast->next != NULL)
        {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast)
            {
                cout << "cycle exists" << endl;
                isCycle = true;
                break;
            }
        }
        // cycle removal
        if (!isCycle)
        {
            cout << "cycle not exist";
            return;
        }
        slow = head;
        if (slow == fast) // whole looop found in LL
        {
            while (fast->next != slow)
            {
                fast = fast->next;
            }
            fast->next = NULL;
        }
        else
        {
            Node *preFast;
            while (slow != fast)
            {
                slow = slow->next;
                preFast = fast;
                fast = fast->next;
            }
            preFast->next = NULL;
        }
    }
    Node *splitAtMid(Node *head)
    {
        Node *slow = head;
        Node *fast = head;
        Node *pre = NULL;

        while (fast != NULL && fast->next != NULL)
        {
            pre = slow;
            slow = slow->next;
            fast = fast->next->next;
        }

        if (pre != NULL)
        {
            pre->next = NULL;
        }

        return slow; // slow == headR;
    }
    Node *merge(Node *head, Node *headR)
    {
        List ans;
        Node *i = head;
        Node *j = headR;
        while (i != NULL && j != NULL)
        {
            if (i->data > j->data)
            {
                ans.push_back(j->data);
                j = j->next;
            }
            else
            {
                ans.push_back(i->data);
                i = i->next;
            }
        }

        while (i != NULL)
        {
            ans.push_back(i->data);
            i = i->next;
        }

        while (j != NULL)
        {
            ans.push_back(j->data);
            j = j->next;
        }

        return ans.head;
    }
    Node *mergeSort(Node *head)
    {
        if (head == NULL || head->next == NULL)
            return head;
        Node *headR = splitAtMid(head);

        Node *left = mergeSort(head);
        Node *right = mergeSort(headR);
        return merge(left, right);
    }

    Node* zigZag(Node *head)
    {
        List sol;
        Node *right = splitAtMid(head);

        Node *revH = reverse(right);

        Node *i = head;
        Node *j = revH;

        while (i != NULL || j != NULL)
        {
            if (i != NULL)
            {
                sol.push_back(i->data);
                i = i->next;
            }

            if (j != NULL)
            {
                sol.push_back(j->data);
                j = j->next;
            }
        }

        return sol.head;
    }
    
     void zigZagM2(Node *head)
    {
        Node* left = head;
        Node *right = splitAtMid(head);

        right = reverse(right);

        Node* rN;
        Node* lN;
        while(left != NULL && right != NULL)
        {
             rN = right->next;
             lN = left->next;
           
            left->next = right;
            right->next = lN;
        
            left = lN;
            if(left != NULL)
            {
                right = rN;
                
            }
           
        }

       right->next = rN;


        
    }


};
int main()
{
    List ll;
    ll.push_front(6);
    ll.push_front(5);
    ll.push_front(4);
    ll.push_front(3);
    ll.push_front(2);
    ll.push_front(1);
    ll.print();
    cout << endl;

   ll.zigZagM2(ll.head);
    ll.print();
    // ll.head = ll.mergeSort(ll.head);

    // ll.print();
    cout << endl;

    return 0;
}