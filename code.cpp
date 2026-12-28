# include <iostream>
using namespace std;

class Node{
     public:
    int data;
    Node* next;
   
    Node(int val)
    {
        data = val;
        next = NULL;
    }
    ~Node()
    {
       // cout<<"~node for data "<<data<<endl;;
        if (next != NULL)
        {
            delete next;
            next = NULL;
        }
    }

};

class List{
       public:
    Node* head;
    Node* tail;

    public:
    List()
    {
        head = NULL;
        tail = NULL;
    }
    ~List()
     {
       // cout<<"~list"<<endl;
         if (head != NULL)
         {
            delete head;
            head = NULL;    
         }
     }
    

    void push_front(int val)
    {
        Node* newNode = new Node(val);  //dynamic 
        if(head == NULL)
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
        Node* newNode = new Node(val);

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
        Node* newNode = new Node(val);
         int count = 0;
        Node* s;
       
        s= head;

        while(count != pos-1)
        {
            s= s->next;
            if(s == NULL)
            {
                cout<<"invalid";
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
        cout<<"LL is empty ";
        Node* temp;
        temp= head;

        head = head->next;
        temp->next = NULL;
        delete temp;

    }
    void pop_back()
    {
        Node* temp = head;

        while (temp->next != tail)   // or while(temp->next->next != NULL) if tail not given 
        {
             temp = temp->next;
        }
         //backward travel is not possible in LL
        tail = temp;
        tail->next = NULL;
        temp = temp->next;
        delete temp;

    }

    int searchItr(int key)
    {
        Node* traverse = head;
         int pos = 0;
        while(traverse != tail->next)
        {
            if(traverse->data == key)
            return pos;
            else
            {
                pos++;
                traverse = traverse->next;
            }

        }
        return -1;
    }
     int helper(int key, Node* temp)
     {
        
        if (temp == NULL)
        return -1;
        if(temp->data == key)
        return 0;
        
        int idx  = helper(key,temp->next);

        if (idx == -1)
        return -1;

        return idx +1;

     }
    int searchRec(int key)
    {
        Node* temp = head;

        return helper(key,temp);

    }

    void print()
    {
        Node* h;
        h = head;
        while (h != NULL)
        {
            cout<<h->data<<"->";
            h = h->next;
        }
        cout<<"NULL";
    }
};
int main()
{
    List ll;

    ll.push_front(3);
    ll.push_front(2); 
    ll.push_front(1);
    
    ll.print();
    cout<<endl;
   
     cout<<ll.searchRec(3);


}