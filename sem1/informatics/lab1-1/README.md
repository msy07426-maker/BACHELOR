# Отчет по лабораторной работе №11
## Тема: «Информационные динамические структуры»

<div align="center">

# 🎓 МИНИСТЕРСТВО ОБРАЗОВАНИЯ И НАУКИ РОССИЙСКОЙ ФЕДЕРАЦИИ
### Кафедра Автоматизированных систем управления (АСУ)

---

## 👤 Студенческая Визитная Карточка

| 📝 Личные данные студента | 🔍 Официальная информация |
| :--- | :--- |
| **ФИО Студента** | <span style="color: #238636;"><b>[Мухаммад Майя]</b></span> |
| **Номер группы** | <span style="color: #1f6feb;"><b>[ИВТ-26-1б]</b></span> |
| **Специальность** | Инженерная информатика (АСУ) |
| **Дисциплина** | Программирование на языке С++ |

</div>

---

## 📌 Постановка задачи

Записи в линейном списке содержат ключевое поле типа `int`. Сформировать однонаправленный список. Поменять местами первый и последний элементы, добавить элемент перед элементом с заданным ключом.

> 🌐 **[EN]** Task setup: Records in a linear list contain a key field of type `int`. Form a singly linked list. Swap the first and last elements, and insert a new element before the element with a specified key.
> 🌐 **[AR]** صياغة المسألة: تحتوي السجلات في القائمة الخطية على حقل مفتاح من النوع `int`. المطلوب تشكيل قائمة مترابطة أحادية الاتجاه، وتبديل العنصر الأول والأخير مكان بعضهما، وإضافة عنصر جديد قبل العنصر الذي يحمل مفتاحاً محدداً.

---

## 🗺️ Блок-схема алгоритма программы (Flowchart)

<div align="center">

### 1. Функция `main()`
<img width="669" height="1943" alt="diagram (58)" src="https://github.com/user-attachments/assets/6a6dbf71-7eab-4a91-94ac-0614994e993b" />

<br><br>

### 2. Функция `addToEnd()`
<img width="600" height="909" alt="diagram (59)" src="https://github.com/user-attachments/assets/876ce1a4-00fc-4f52-baaa-ca05956bc15c" />

<br><br>

### 3. Функция `printList()`
<img width="498" height="1188" alt="diagram (60)" src="https://github.com/user-attachments/assets/73e17c35-db4d-401e-975d-5caf0ecddd6b" />

<br><br>

### 4. Функция `swapFirstAndLast()`
<img width="1043" height="1073" alt="diagram (61)" src="https://github.com/user-attachments/assets/b1c7ab4c-fe64-4049-a630-b2d56bed17e3" />

<br><br>

### 5. Функция `insertBeforeKey()`
<img width="1421" height="1252" alt="diagram (62)" src="https://github.com/user-attachments/assets/412fa2e9-0f6b-482a-985e-747c59030e8a" />

<br><br>

### 6. Функция `clearList()`
<img width="549" height="418" alt="diagram (63)" src="https://github.com/user-attachments/assets/33d4e9cc-3283-4bed-9969-062c9a5b0f11" />

</div>
---

## 🧩 Пошаговый разбор кода (Step-by-Step Code Explanation)

### 🔹 Шаг 1: Подключение библиотек и описание структуры узла

```cpp
#include <iostream>

using namespace std;


struct Node
{
    int key;
    Node* next;
};
```

Подключается библиотека `iostream` для ввода и вывода данных через консоль. Определяется структура `Node`, содержащая целочисленное ключевое поле `key` и указатель `next` на следующий узел списка.

> 🌐 **[EN]** Includes `iostream` for console input/output. Defines the `Node` structure containing an integer `key` field and a `next` pointer to the subsequent node.
> 🌐 **[AR]** استدعاء مكتبة `iostream` للإدخال والإخراج عبر الشاشة، وتعريف بنية العقدة `Node` التي تحتوي على حقل المفتاح الصحيح `key` ومؤشر `next` يشير إلى العقدة التالية في القائمة.

---

### 🔹 Шаг 2: Функция добавления элемента в конец списка (`addToEnd`)

```cpp

void addToEnd(Node*& head, int value)
{
    Node* newNode = new Node;
    newNode->key = value;
    newNode->next = nullptr;


    if (head == nullptr)
    {
        head = newNode;
        return;
    }


    Node* current = head;
    while (current->next != nullptr)
    {
        current = current->next;
    }


    current->next = newNode;
}
```

Выделяется динамическая память под новый узел `newNode`. Если список пуст (`head == nullptr`), новый узел становится первым. В противном случае цикл `while` находит последний узел списка и привязывает к нему новый элемент.

> 🌐 **[EN]** Allocates dynamic memory for `newNode`. If the list is empty (`head == nullptr`), it becomes the first node. Otherwise, a `while` loop traverses to the end and links the new element.
> 🌐 **[AR]** حجز مساحة في الذاكرة للعقدة الجديدة `newNode`. إذا كانت القائمة فارغة تصبح هي البداية، وإلا تنتقل الحلقة لنهاية القائمة وتربط العقدة الجديدة بآخر عنصر.

---

### 🔹 Шаг 3: Функция вывода списка на экран (`printList`)

```cpp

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
```

Функция проверяет, не пуст ли список, а затем последовательно проходит по всем узлам от `head` до `nullptr`, наглядно отображая связи между элементами в консоли.

> 🌐 **[EN]** Checks if the list is empty, then sequentially traverses all nodes from `head` to `nullptr`, visually displaying the links between elements in the console.
> 🌐 **[AR]** تتحقق الدالة مما إذا كانت القائمة فارغة، ثم تمر على جميع العقد بالترتيب من البداية وحتى `nullptr` لطباعة الروابط بين العناصر بوضوح على الشاشة.

---

### 🔹 Шаг 4: Функция обмена первого и последнего элементов (`swapFirstAndLast`)

```cpp

bool swapFirstAndLast(Node*& head)
{

    if (head == nullptr || head->next == nullptr)
    {
        return false;
    }

    Node* beforeLast = nullptr;
    Node* last = head;


    while (last->next != nullptr)
    {
        beforeLast = last;
        last = last->next;
    }


    if (head->next == last)
    {
        last->next = head;
        head->next = nullptr;
        head = last;
        return true;
    }


    last->next = head->next;
    beforeLast->next = head;
    head->next = nullptr;
    head = last;

    return true;
}
```

Если в списке меньше двух элементов, обмен не выполняется. Иначе программа находит последний (`last`) и предпоследний (`beforeLast`) узлы и переопределяет указатели так, чтобы первый и последний элементы поменялись местами без копирования данных.

> 🌐 **[EN]** If the list has fewer than two elements, no swap occurs. Otherwise, it locates the last (`last`) and second-to-last (`beforeLast`) nodes and updates pointers so the first and last elements swap places.
> 🌐 **[AR]** إذا كانت القائمة تحتوي على أقل من عنصرين لا يتم التبديل. وإلا تبحث الدالة عن العقدة الأخيرة `last` وما قبل الأخيرة `beforeLast`، وتعيد توجيه المؤشرات لتبديل مكان العنصر الأول والأخير.

---

### 🔹 Шаг 5: Функция вставки нового элемента перед заданным ключом (`insertBeforeKey`)

```cpp

bool insertBeforeKey(Node*& head, int targetKey, int newValue)
{
    if (head == nullptr)
    {
        return false;
    }


    if (head->key == targetKey)
    {
        Node* newNode = new Node;
        newNode->key = newValue;
        newNode->next = head;
        head = newNode;
        return true;
    }


    Node* current = head;
    while (current->next != nullptr && current->next->key != targetKey)
    {
        current = current->next;
    }


    if (current->next != nullptr)
    {
        Node* newNode = new Node;
        newNode->key = newValue;
        newNode->next = current->next;
        current->next = newNode;
        return true;
    }


    return false;
}
```

Если заданный ключ (`targetKey`) находится в голове списка, новый узел вставляется перед `head`. В остальных случаях цикл ищет узел, стоящий перед искомым элементом, и встраивает новый узел между ними.

> 🌐 **[EN]** If `targetKey` is at the head of the list, the new node is inserted before `head`. Otherwise, the loop finds the node preceding the target element and inserts the new node between them.
> 🌐 **[AR]** إذا كان المفتاح المطلوب `targetKey` في أول القائمة، تُضاف العقدة الجديدة في البداية. وإلا تبحث الحلقة عن العقدة التي تسبق المفتاح المطلوب وتدرج العقدة الجديدة بينهما.

---

### 🔹 Шаг 6: Освобождение памяти (`clearList`) и главная функция (`main`)

```cpp

void clearList(Node*& head)
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}
```

В функции `main()` пошагово выполняются: ввод элементов списка, обмен граничных узлов, вставка нового элемента по ключу и вывод результатов каждого этапа. В конце вызывается `clearList()` для полного освобождения динамической памяти.

> 🌐 **[EN]** In `main()`, the program sequentially executes: list creation, swapping boundary nodes, inserting a new element by key, and printing results at each stage. Finally, `clearList()` frees all dynamic memory.
> 🌐 **[AR]** في الدالة الرئيسية `main()` يتم تنفيذ الخطوات بالتسلسل: إنشاء القائمة، تبديل العنصر الأول والأخير، إضافة عنصر جديد قبل المفتاح، وطباعة النتيجة بعد كل خطوة. وفي النهاية تُستدعى `clearList()` لتنظيف الذاكرة بالكامل.

---

## 💻 Полный исходный код программы (Full Source Code)


```cpp
#include <iostream>

using namespace std;


struct Node
{
    int key;
    Node* next;
};


void addToEnd(Node*& head, int value)
{
    Node* newNode = new Node;
    newNode->key = value;
    newNode->next = nullptr;


    if (head == nullptr)
    {
        head = newNode;
        return;
    }


    Node* current = head;
    while (current->next != nullptr)
    {
        current = current->next;
    }


    current->next = newNode;
}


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


bool swapFirstAndLast(Node*& head)
{

    if (head == nullptr || head->next == nullptr)
    {
        return false;
    }

    Node* beforeLast = nullptr;
    Node* last = head;


    while (last->next != nullptr)
    {
        beforeLast = last;
        last = last->next;
    }

    if (head->next == last)
    {
        last->next = head;
        head->next = nullptr;
        head = last;
        return true;
    }


    last->next = head->next;
    beforeLast->next = head;
    head->next = nullptr;
    head = last;

    return true;
}

bool insertBeforeKey(Node*& head, int targetKey, int newValue)
{
    if (head == nullptr)
    {
        return false;
    }


    if (head->key == targetKey)
    {
        Node* newNode = new Node;
        newNode->key = newValue;
        newNode->next = head;
        head = newNode;
        return true;
    }


    Node* current = head;
    while (current->next != nullptr && current->next->key != targetKey)
    {
        current = current->next;
    }


    if (current->next != nullptr)
    {
        Node* newNode = new Node;
        newNode->key = newValue;
        newNode->next = current->next;
        current->next = newNode;
        return true;
    }


    return false;
}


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
```

---

## 🖥️ Пример работы программы (Консоль)

```text
====================================================
   LAB 11: SINGLY LINKED LIST OPERATIONS            
====================================================

[STEP 1] Creating the singly linked list
How many elements do you want to add? 4
 -> Enter integer key for element #1: 10
 -> Enter integer key for element #2: 20
 -> Enter integer key for element #3: 30
 -> Enter integer key for element #4: 40

Result: The list has been created successfully:
   [10] -> [20] -> [30] -> [40] -> NULL

----------------------------------------------------

[STEP 2] Swapping the first and last elements...
Result: First and last elements have been swapped!
Updated list:
   [40] -> [20] -> [30] -> [10] -> NULL

----------------------------------------------------

[STEP 3] Inserting a new element before a target key
 -> Enter the target key you want to insert before: 30
 -> Enter the new integer value to insert: 99

Processing insertion...
Result: Successfully inserted [99] before!
Final list:
   [40] -> [20] -> [99] -> [30] -> [10] -> NULL

====================================================
   Program finished. Memory has been cleared.       
====================================================
```

---

## ✅ Вывод

В ходе выполнения лабораторной работы №11 были изучены принципы организации динамических структур данных в языке C++ и работа с указателями. Были успешно реализованы функции формирования однонаправленного линейного списка, перестановки его первого и последнего элементов путем изменения связей между узлами, вставки нового элемента перед заданным ключом, а также корректного освобождения выделенной динамической памяти.


