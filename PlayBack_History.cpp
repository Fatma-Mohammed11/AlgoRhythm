#include "PlayBack_History.h"
#include <iostream>
using namespace std;

PlayBack_History::PlayBack_History() { // Default Constructor
    current = -1;
    hasCurrent = false;
}

void PlayBack_History::play(int songId) {

    if (hasCurrent) { // لو في اغنية شغالة دلوقتي يحفظ ال id بتاعها عشان اقدر ارجعلها
        historyStack.push(current);
    }

    // لو مفيش اغنية كانت شغالة يبدأ يحط اغنية جديدة ويقول ان في اغنية شغالة
    current = songId;
    hasCurrent = true;

    undoStack.clear(); // لو رجعت خطوة وقررت اطلع اضيف اغنية قدام مش منطقي افضل محتفظة باللي فات
}

void PlayBack_History::showHistory() const {

    cout << "Current Song: ";

    if (hasCurrent) cout << current << "\n";
    else  cout << "No song is playing\n";

    cout << "Playback History:\n";
    historyStack.display();

}

void PlayBack_History::previous() {

    if (historyStack.is_empty()) {
        cout << "No previous song!\n";
        return;
    }

    // historyStack: 10 20
    // Current: 30
    undoStack.push(current); // الخطوة دي مهمة عشان لو قرر يعمل undo اكون انا اصلا مخزناهم ف ال undo

    current = historyStack.pop(); // بخزن رقم الاغنية اللي شغالة
    hasCurrent = true; // بقوله ان فيه اغنية شغالة حاليا

    cout << "Playing previous song: " << current << "\n";
}

void PlayBack_History::undo() {

    if (undoStack.is_empty()) {
        cout << "Nothing to undo!\n";
        return;
    }

    // لأننا هنرجع للأغنية اللي في undoStack
    // فمحتاجين نحفظ الأغنية اللي شغالة حاليًا عشان نقدر نرجعلها باستخدام Previous
    historyStack.push(current);

    // historyStack: 10 20
    // Current: 30

    current = undoStack.pop();

    cout << "Undo: Playing song " << current << "\n";
}