ListNode* removeElements(ListNode* head, int val) {
    if(head == nullptr){
        head = nullptr;
        return head;
    }
    ListNode *temp = head;
    ListNode *prev = nullptr;
    while(temp){
    if(temp ->val ==val){
        if(prev == nullptr){
            head = head ->next;
            delete temp;
            temp = head;
        }
        else{
            prev ->next = temp ->next;
            delete temp;
            temp = prev ->next;
        }
    }
    else{
        prev = temp;
        temp = temp ->next;
    }
  }
   return head;
}