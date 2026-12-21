// Header Guards for Declaration classes, functions

#ifndef ALGORHYTHM_PLAYBACK_HISTORY_H // يتأكد ان الملف مش متعرف
#define ALGORHYTHM_PLAYBACK_HISTORY_H // ينزل يعرف الملف

struct Node { // linked list for Declaration linked list

    int songId;
    Node* next;

    Node(int id, Node* n);

};

struct Stack {

private:
    Node* head;
    int size;

public:
    Stack();
    ~Stack();

    void push(int id);
    int pop();
    [[nodiscard]] int top() const; // وظيفتها انه ميتجاهلش القيمة اللي هيرجعها
    [[nodiscard]] bool is_empty() const; // وظيفتها انه ميتجاهلش القيمة اللي هيرجعها
    void display() const;
    void clear();

    //  بيمنع إنشاء Stack جديد عن طريق نسخ Stack موجود
    Stack(const Stack&) = delete; // copy constructor

    // لو رحت كتبت داخل ال main كده يطلع ايرور Stack s1 = s2

    // بيمنع نسخ Stack موجود داخل Stack موجود بالفعل
    Stack& operator=(const Stack&) = delete; // Copy Assignment

};

class PlayBack_History {

    // two objects
    Stack historyStack; // for previous songs
    Stack undoStack; // for undo

    int current; // يخزن رقم الاغنية اللي شغالة حاليا
    bool hasCurrent; // يحدد هل فيه اغنية شغالة ولا لا

public:
    PlayBack_History();

    void play(int songId);
    void showHistory() const;
    void previous();
    void undo();

};

#endif