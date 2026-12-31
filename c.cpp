#include <iostream>
#include <list>
#include <iterator>
using namespace std;

void print(list<int> ll)
{
    list<int>::iterator itr;

    for (itr = ll.begin(); itr != ll.end(); itr++)
    {
        cout << (*itr) << "->";
    }

    cout << "NULL" << endl;
}

list<int>::iterator splitMid(list<int>::iterator head)
{
     int size = 0;
     list<int>::iterator temp = head;
     list<int>::iterator headR = head;

     while(*temp != NULL)
     {
         size++;
         temp++;
     }
     int pos = size/2;
     
     int count =0;
     while (count < pos)
     {
        count++;
        headR++;
     }

     return headR;
}

void mergeSort(list<int>::iterator head)
{
   list<int>::iterator slow = head;
   list<int>::iterator fast = head;
   list<int>::iterator pre; 
   *pre= NULL;
   while( *fast != NULL || *fast++ != NULL)
   {
       *pre = *slow;
       slow++;
       fast++;
       fast++;
   }

   while(*pre != NULL)
   {
       *(++pre) =NULL;
   }

   

}

int main()
{
    list<int> ll;

    ll.push_back(1);
    ll.push_back(2);
    ll.push_back(3);
    ll.push_back(4);
    list<int>::iterator head;
    head = ll.begin();
    mergeSort(head);
    return 0;
}