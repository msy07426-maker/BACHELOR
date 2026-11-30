#include <iostream>

using namespace std;

// بنية تمثل عنصراً (عقدة) واحداً في القائمة المترابطة
struct Node
{
    int key;
    Node* next;
};

// دالة لإضافة عنصر جديد إلى نهاية القائمة
void addToEnd(Node*& head, int value)
{
    Node* newNode = new Node;
    newNode->key = value;
    newNode->next = nullptr;

    // إذا كانت القائمة فارغة، يصبح العنصر الجديد هو الأول
    if (head == nullptr)
    {
        head = newNode;
        return;
    }

    // الانتقال إلى آخر عنصر في القائمة
    Node* current = head;
    while (current->next != nullptr)
    {
        current = current->next;
    }

    // ربط العنصر الجديد بنهاية القائمة
    current->next = newNode;
}

// دالة لطباعة عناصر القائمة الحالية بشكل واضح للمستخدم
void printList(Node* head)
{
    if (head == nullptr)
    {
        cout << "   [List is empty]\n";
        return;
    }

    cout << "   ";
    Node* current = head;
    while (current != nullptr)
    {
        cout << "[" << current->key << "]";
        if (current->next != nullptr)
        {
            cout << " -> ";
        }
        current = current->next;
    }
    cout << " -> NULL\n";
}

// دالة لتبديل مكان العنصر الأول والعنصر الأخير في القائمة
bool swapFirstAndLast(Node*& head)
{
    // لا يمكن التبديل إذا كانت القائمة فارغة أو تحتوي على عنصر واحد فقط
    if (head == nullptr || head->next == nullptr)
    {
        return false;
    }

    Node* beforeLast = nullptr;
    Node* last = head;

    // البحث عن العنصر الأخير والعنصر الذي يسبقه مباشرة
    while (last->next != nullptr)
    {
        beforeLast = last;
        last = last->next;
    }

    // حالة خاصة: القائمة تحتوي على عنصرين فقط
    if (head->next == last)
    {
        last->next = head;
        head->next = nullptr;
        head = last;
        return true;
    }

    // الحالة العامة: القائمة تحتوي على 3 عناصر أو أكثر
    last->next = head->next;
    beforeLast->next = head;
    head->next = nullptr;
    head = last;

    return true;
}

// دالة لإضافة عنصر جديد قبل العنصر الذي يحمل المفتاح المطلوب
bool insertBeforeKey(Node*& head, int targetKey, int newValue)
{
    if (head == nullptr)
    {
        return false;
    }

    // الحالة الأولى: المفتاح المطلوب موجود في أول عنصر في القائمة
    if (head->key == targetKey)
    {
        Node* newNode = new Node;
        newNode->key = newValue;
        newNode->next = head;
        head = newNode;
        return true;
    }

    // الحالة الثانية: البحث عن العنصر الذي يسبق العنصر صاحب المفتاح المطلوب
    Node* current = head;
    while (current->next != nullptr && current->next->key != targetKey)
    {
        current = current->next;
    }

    // إذا تم العثور على المفتاح المطلوب، نقوم بإدراج العنصر الجديد قبله
    if (current->next != nullptr)
    {
        Node* newNode = new Node;
        newNode->key = newValue;
        newNode->next = current->next;
        current->next = newNode;
        return true;
    }

    // لم يتم العثور على المفتاح المطلوب في القائمة
    return false;
}

// دالة لتحرير وتنظيف الذاكرة المحجوزة قبل إغلاق البرنامج
void clearList(Node*& head)
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main()
{
    Node* head = nullptr;
    int n;

    cout << "====================================================\n";
    cout << "   LAB 11: SINGLY LINKED LIST OPERATIONS            \n";
    cout << "====================================================\n\n";

    // الخطوة 1: إنشاء القائمة المترابطة
    cout << "[STEP 1] Creating the singly linked list\n";
    cout << "How many elements do you want to add? ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Error: Number of elements must be greater than 0.\n";
        return 0;
    }

    for (int i = 1; i <= n; ++i)
    {
        int value;
        cout << " -> Enter integer key for element #" << i << ": ";
        cin >> value;
        addToEnd(head, value);
    }

    cout << "\nResult: The list has been created successfully:\n";
    printList(head);
    cout << "\n----------------------------------------------------\n\n";

    // الخطوة 2: تبديل العنصر الأول والأخير
    cout << "[STEP 2] Swapping the first and last elements...\n";
    if (swapFirstAndLast(head))
    {
        cout << "Result: First and last elements have been swapped!\n";
        cout << "Updated list:\n";
        printList(head);
    }
    else
    {
        cout << "Notice: Not enough elements to perform a swap (need at least 2).\n";
    }
    cout << "\n----------------------------------------------------\n\n";

    // الخطوة 3: إضافة عنصر جديد قبل مفتاح محدد
    int targetKey;
    int newValue;

    cout << "[STEP 3] Inserting a new element before a target key\n";
    cout << " -> Enter the target key you want to insert before: ";
    cin >> targetKey;

    cout << " -> Enter the new integer value to insert: ";
    cin >> newValue;

    cout << "\nProcessing insertion...\n";
    if (insertBeforeKey(head, targetKey, newValue))
    {
        cout << "Result: Successfully inserted [" << newValue << "] before [" << targetKey << "]!\n";
        cout << "Final list:\n";
        printList(head);
    }
    else
    {
        cout << "Notice: Target key [" << targetKey << "] was NOT found in the list.\n";
        cout << "The list remains unchanged:\n";
        printList(head);
    }

    cout << "\n====================================================\n";
    cout << "   Program finished. Memory has been cleared.       \n";
    cout << "====================================================\n";

    // تنظيف الذاكرة الديناميكية
    clearList(head);

    return 0;
}
