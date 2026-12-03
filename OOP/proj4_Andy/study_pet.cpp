// =====================================================================
//  Study Pet Tracker (공부 펫 키우기)
//  할 일을 완료하면 펫이 경험치를 얻고, 레벨업과 진화를 하는 C++ 콘솔 프로그램
//
//  컴파일:  g++ -std=c++11 study_pet.cpp -o pet
//  실행:    ./pet
// =====================================================================
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>   // sort
#include <stdexcept>   // invalid_argument, out_of_range, logic_error
#include <limits>      // numeric_limits (잘못된 입력 줄 버리기)
#include <cstdlib>     // exit
using namespace std;

// =====================================================================
// [1] Pet : 모든 펫의 부모 클래스 (추상 클래스)
//     - 순수 가상 함수(= 0)가 있으므로 Pet 객체는 직접 만들 수 없고,
//       Cat / Dragon / Slime 같은 자식 클래스만 만들 수 있다.
// =====================================================================
class Pet {
protected:                  // 자식 클래스는 접근할 수 있고, 밖에서는 접근할 수 없다 (캡슐화)
    string name;
    int level;
    int exp;

public:
    Pet(const string& n, int lv = 1, int e = 0) : name(n), level(lv), exp(e) {}

    // 가상 소멸자: Pet* 로 delete 해도 자식(Cat 등)의 소멸자까지 호출되게 한다.
    virtual ~Pet() {}

    // ----- 순수 가상 함수: 자식 클래스가 반드시 자기 방식으로 구현해야 한다 -----
    virtual string kind() const = 0;      // 종류 이름 ("Cat") - 파일 저장/불러오기에 사용
    virtual string species() const = 0;   // 지금 모습의 이름 ("아기 고양이")
    virtual string speak() const = 0;     // 펫이 하는 말
    virtual string evolve() const = 0;    // 진화했을 때 나오는 메시지

    // ----- 일반 함수: 모든 펫이 똑같이 쓴다 -----
    // 진화 단계는 레벨로 계산한다 (1~4레벨: 1단계, 5~9레벨: 2단계, 10레벨~: 3단계).
    // 값을 따로 저장하지 않으므로 파일에서 불러와도 자동으로 맞는다.
    int stage() const { return level >= 10 ? 3 : (level >= 5 ? 2 : 1); }

    int expToNext() const { return level * 50; }   // 다음 레벨까지 필요한 경험치

    string getName() const { return name; }        // 값을 바꾸지 않는 함수 뒤에는 const
    int getLevel() const { return level; }
    int getExp() const { return exp; }

    // 경험치를 받는다. 레벨업과 진화는 여기서 처리하고, 결과 메시지를 돌려준다.
    string addExp(int amount) {
        string msg = name + " 경험치 +" + to_string(amount) + "\n";
        exp += amount;
        while (exp >= expToNext()) {      // 한 번에 여러 레벨이 오를 수도 있어서 while
            exp -= expToNext();           // 현재 레벨의 필요량을 빼고
            ++level;                      // 레벨을 올린다
            msg += "  레벨 업! " + name + " Lv." + to_string(level) + "\n";
            if (level == 5 || level == 10)
                msg += "  " + evolve() + "\n";   // 다형성: 종류마다 다른 evolve()가 실행된다
        }
        return msg;
    }

    // ----- 연산자 오버로딩 -----
    // a < b : 레벨이 낮으면 작고, 레벨이 같으면 경험치로 비교한다.
    bool operator<(const Pet& other) const {
        if (level != other.level) return level < other.level;
        return exp < other.exp;
    }

    // cout << pet;  으로 펫 정보를 출력한다.
    friend ostream& operator<<(ostream& out, const Pet& p) {
        out << "[" << p.kind() << "] " << p.name << " (" << p.species() << ")  Lv." << p.level
            << "  EXP " << p.exp << "/" << p.expToNext();
        return out;
    }
};

// 순위를 정할 때 쓰는 비교 함수: 높은 펫이 앞으로 오게 한다. (Pet의 operator< 사용)
bool higherFirst(const Pet* a, const Pet* b) { return *b < *a; }

// =====================================================================
// [2] Cat / Dragon / Slime : Pet을 상속한 자식 클래스
//     - 순수 가상 함수 4개를 각자의 방식으로 구현한다 (override).
// =====================================================================
class Cat : public Pet {
public:
    Cat(const string& n, int lv = 1, int e = 0) : Pet(n, lv, e) {}

    string kind() const override { return "Cat"; }
    string species() const override {
        switch (stage()) {
            case 1:  return "아기 고양이";
            case 2:  return "고양이";
            default: return "호랑이";
        }
    }
    string speak() const override { return "야옹~ 오늘도 공부했어?"; }
    string evolve() const override {
        return name + "의 털이 반짝이며 '" + species() + "'(으)로 진화했어요!";
    }
};

class Dragon : public Pet {
public:
    Dragon(const string& n, int lv = 1, int e = 0) : Pet(n, lv, e) {}

    string kind() const override { return "Dragon"; }
    string species() const override {
        switch (stage()) {
            case 1:  return "아기 용";
            case 2:  return "청년 용";
            default: return "고대 용";
        }
    }
    string speak() const override { return "크앙! 불꽃 같은 집중력을 보여줘!"; }
    string evolve() const override {
        return name + "의 날개가 커지며 '" + species() + "'(으)로 진화했어요!";
    }
};

class Slime : public Pet {
public:
    Slime(const string& n, int lv = 1, int e = 0) : Pet(n, lv, e) {}

    string kind() const override { return "Slime"; }
    string species() const override {
        switch (stage()) {
            case 1:  return "슬라임";
            case 2:  return "킹 슬라임";
            default: return "슬라임 신";
        }
    }
    string speak() const override { return "말랑말랑~ 조금만 더 해보자!"; }
    string evolve() const override {
        return name + "의 몸이 부풀어 오르며 '" + species() + "'(으)로 진화했어요!";
    }
};

// 종류 이름(문자열)으로 알맞은 펫을 만들어 주는 함수 (팩토리 함수).
// 입양할 때와 파일에서 불러올 때 둘 다 이 함수를 쓴다.
// new로 만든 객체의 주소를 돌려주고, 모르는 종류면 nullptr을 돌려준다.
Pet* createPet(const string& kind, const string& name, int level = 1, int exp = 0) {
    if (kind == "Cat")    return new Cat(name, level, exp);
    if (kind == "Dragon") return new Dragon(name, level, exp);
    if (kind == "Slime")  return new Slime(name, level, exp);
    return nullptr;
}

// =====================================================================
// [3] Task : 모든 할 일의 부모 클래스 (추상 클래스)
//     - 할 일 종류마다 "얼마의 경험치를 주는가(reward)"가 다르다.
// =====================================================================
class Task {
protected:
    string title;
    int minutes;
    bool done;

public:
    Task(const string& t, int m) : title(t), minutes(m), done(false) {
        // 잘못된 값이면 예외를 던진다 (예외 처리)
        if (m <= 0) throw invalid_argument("시간은 1분 이상이어야 해요.");
    }
    virtual ~Task() {}

    virtual int reward() const = 0;        // 완료했을 때 얻는 경험치
    virtual string category() const = 0;   // "공부", "운동", "독서"

    int getMinutes() const { return minutes; }
    bool isDone() const { return done; }
    void markDone() { done = true; }

    // 한 줄 설명. reward()와 category()는 가상 함수라서 종류에 맞는 값이 나온다.
    string describe() const {
        return "[" + category() + "] " + title + " (" + to_string(minutes) + "분, +"
               + to_string(reward()) + " EXP)" + (done ? " (완료)" : "");
    }
};

class StudyTask : public Task {            // 공부: 분당 2점
public:
    StudyTask(const string& t, int m) : Task(t, m) {}
    int reward() const override { return minutes * 2; }
    string category() const override { return "공부"; }
};

class ExerciseTask : public Task {         // 운동: 분당 3점
public:
    ExerciseTask(const string& t, int m) : Task(t, m) {}
    int reward() const override { return minutes * 3; }
    string category() const override { return "운동"; }
};

class ReadingTask : public Task {          // 독서: 분당 1점 + 보너스 10점
public:
    ReadingTask(const string& t, int m) : Task(t, m) {}
    int reward() const override { return minutes + 10; }
    string category() const override { return "독서"; }
};

// =====================================================================
// [4] Tracker : 펫과 할 일을 모두 가지고 전체를 관리하는 클래스
//     - 컴포지션: Tracker가 Pet / Task 객체를 "소유"하고, 소멸자에서 delete 한다.
// =====================================================================
class Storage;   // 아래에서 정의할 클래스 이름만 미리 알려 준다

class Tracker {
private:
    vector<Pet*> pets;       // 포인터를 담아야 Cat, Dragon 등 여러 종류를 한 곳에 담을 수 있다
    vector<Task*> tasks;
    int day;                 // 지금이 며칠째인지
    int streak;              // 연속으로 할 일을 한 날 수
    bool doneToday;          // 오늘 할 일을 하나라도 끝냈는지
    int totalMinutes;        // 지금까지 완료한 시간(분)
    int completedCount;      // 지금까지 완료한 할 일 개수

    friend class Storage;    // Storage는 파일 저장/불러오기를 위해 private 멤버에 접근할 수 있다

    // 가지고 있는 펫과 할 일을 모두 delete 한다.
    void clear() {
        for (size_t i = 0; i < pets.size(); i++) delete pets[i];
        for (size_t i = 0; i < tasks.size(); i++) delete tasks[i];
        pets.clear();
        tasks.clear();
    }

public:
    Tracker() : day(1), streak(0), doneToday(false), totalMinutes(0), completedCount(0) {}

    // 포인터를 소유하는 클래스라서 복사를 막는다 (복사하면 같은 객체를 두 번 delete 하게 된다).
    Tracker(const Tracker&) = delete;
    Tracker& operator=(const Tracker&) = delete;

    ~Tracker() { clear(); }

    int getDay() const { return day; }
    int getStreak() const { return streak; }
    int petCount() const { return (int)pets.size(); }
    int taskCount() const { return (int)tasks.size(); }

    // 펫을 받아서 소유한다.
    void adoptPet(Pet* p) { pets.push_back(p); }

    // 할 일을 받아서 소유한다.
    void addTask(Task* t) { tasks.push_back(t); }

    // taskIdx번 할 일을 완료하고, petIdx번 펫이 경험치를 받는다. (번호는 0부터)
    string completeTask(int taskIdx, int petIdx) {
        if (taskIdx < 0 || taskIdx >= (int)tasks.size()) throw out_of_range("없는 할 일 번호예요.");
        if (petIdx < 0 || petIdx >= (int)pets.size()) throw out_of_range("없는 펫 번호예요.");

        Task* t = tasks[taskIdx];
        if (t->isDone()) throw logic_error("이미 완료한 할 일이에요.");

        t->markDone();
        doneToday = true;
        totalMinutes += t->getMinutes();
        ++completedCount;

        // 다형성: reward()는 StudyTask / ExerciseTask / ReadingTask 마다 다르게 계산된다.
        return pets[petIdx]->addExp(t->reward());
    }

    void showPets() const {
        if (pets.empty()) {
            cout << "아직 펫이 없어요. 1번 메뉴로 입양해 보세요.\n";
            return;
        }
        for (size_t i = 0; i < pets.size(); i++) {
            cout << i + 1 << ". " << *pets[i] << "\n";             // operator<< 사용
            cout << "     \"" << pets[i]->speak() << "\"\n";       // 다형성: 종류마다 다른 말
        }
    }

    void showTasks() const {
        if (tasks.empty()) {
            cout << "등록된 할 일이 없어요. 2번 메뉴로 추가해 보세요.\n";
            return;
        }
        for (size_t i = 0; i < tasks.size(); i++)
            cout << i + 1 << ". " << tasks[i]->describe() << "\n";
    }

    // 레벨이 높은 순서로 순위를 출력한다.
    void ranking() const {
        if (pets.empty()) {
            cout << "순위를 매길 펫이 없어요.\n";
            return;
        }
        vector<Pet*> sorted = pets;                        // 포인터만 복사 (원래 순서는 그대로 유지)
        sort(sorted.begin(), sorted.end(), higherFirst);   // Pet::operator< 로 비교해서 정렬
        for (size_t i = 0; i < sorted.size(); i++)
            cout << i + 1 << "위  " << *sorted[i] << "\n";
    }

    // 하루를 넘긴다. 오늘 할 일을 하나라도 했으면 연속 기록이 늘고, 아니면 끊긴다.
    string nextDay() {
        string msg;
        if (doneToday) {
            ++streak;
            msg += to_string(streak) + "일 연속 달성!\n";
        } else {
            if (streak > 0) msg += "오늘 한 일이 없어서 연속 기록이 끊겼어요.\n";
            streak = 0;
        }

        // 3일 이상 연속이면 모든 펫에게 보너스 경험치를 준다.
        if (streak >= 3) {
            msg += "연속 보너스!\n";
            for (size_t i = 0; i < pets.size(); i++)
                msg += pets[i]->addExp(streak * 5);
        }

        ++day;
        doneToday = false;

        // 완료한 할 일은 새 날이 되면 정리한다 (delete 하고 목록에서 뺀다).
        vector<Task*> remain;
        for (size_t i = 0; i < tasks.size(); i++) {
            if (tasks[i]->isDone()) delete tasks[i];
            else remain.push_back(tasks[i]);
        }
        tasks = remain;

        msg += to_string(day) + "일째가 시작됐어요.\n";
        return msg;
    }

    string stats() const {
        return "날짜: " + to_string(day) + "일째 / 연속 " + to_string(streak) + "일\n"
             + "완료한 할 일: " + to_string(completedCount) + "개 (총 " + to_string(totalMinutes) + "분)\n"
             + "펫: " + to_string(pets.size()) + "마리\n";
    }
};

// =====================================================================
// [5] Storage : 파일에 저장하고 불러오는 클래스 (파일 입출력)
//     파일 형식 (한 줄에 하나):
//         DAY <날짜> <연속일> <총시간> <완료개수>
//         PET <종류> <이름> <레벨> <경험치>
// =====================================================================
class Storage {
private:
    string filename;

public:
    Storage(const string& f) : filename(f) {}

    bool save(const Tracker& t) const {
        ofstream out(filename.c_str());       // 파일을 쓰기용으로 연다
        if (!out) return false;

        out << "DAY " << t.day << " " << t.streak << " " << t.totalMinutes << " " << t.completedCount << "\n";
        for (size_t i = 0; i < t.pets.size(); i++) {
            out << "PET " << t.pets[i]->kind() << " " << t.pets[i]->getName() << " "
                << t.pets[i]->getLevel() << " " << t.pets[i]->getExp() << "\n";
        }
        return true;
    }

    bool load(Tracker& t) const {
        ifstream in(filename.c_str());        // 파일을 읽기용으로 연다
        if (!in) return false;                // 파일이 없으면 실패

        t.clear();                            // 기존 데이터는 지우고 파일 내용으로 바꾼다
        t.doneToday = false;

        string tag;dd
        while (in >> tag) {                   // 단어를 하나 읽고, 그 단어로 어떤 줄인지 구분한다
            if (tag == "DAY") {
                in >> t.day >> t.streak >> t.totalMinutes >> t.completedCount;
            } else if (tag == "PET") {
                string kind, name;
                int level, exp;
                in >> kind >> name >> level >> exp;
                Pet* p = createPet(kind, name, level, exp);   // 종류에 맞는 펫을 새로 만든다
                if (p != nullptr) t.pets.push_back(p);
            }
        }
        return true;
    }
};

// =====================================================================
// [6] 입력 도우미 함수들 (잘못된 입력이 들어와도 프로그램이 죽지 않게 한다)
// =====================================================================
void checkEof() {
    if (cin.eof()) {
        cout << "\n입력이 끝나서 종료해요.\n";
        exit(0);
    }
}

// 숫자를 입력받는다. 숫자가 아니면 다시 묻는다.
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) return value;
        checkEof();
        cin.clear();                                          // 입력 스트림의 오류 상태를 풀고
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // 잘못 입력한 줄을 버린다
        cout << "숫자를 입력해 주세요.\n";
    }
}

// 공백이 없는 단어 하나를 입력받는다 (펫 이름용).
string readWord(const string& prompt) {
    string s;
    cout << prompt;
    cin >> s;
    checkEof();
    return s;
}

// 공백이 있는 한 줄을 입력받는다 (할 일 제목용).
string readLine(const string& prompt) {
    string s;
    cout << prompt;
    cin >> ws;            // 앞에 남아 있는 줄바꿈과 공백을 건너뛴다
    getline(cin, s);
    checkEof();
    return s;
}

// =====================================================================
// [7] 메뉴 동작 함수들과 main
// =====================================================================
void adoptMenu(Tracker& tracker) {
    cout << "1. 고양이(Cat)  2. 드래곤(Dragon)  3. 슬라임(Slime)\n";
    int k = readInt("종류: ");
    string name = readWord("이름(공백 없이): ");

    string kind;
    if (k == 1) kind = "Cat";
    else if (k == 2) kind = "Dragon";
    else if (k == 3) kind = "Slime";
    else throw invalid_argument("1~3 중에서 골라 주세요.");

    Pet* p = createPet(kind, name);   // new로 만들어진 펫
    tracker.adoptPet(p);              // 이제부터 tracker가 이 펫을 소유한다
    cout << name << "을(를) 입양했어요!  \"" << p->speak() << "\"\n";
}

void addTaskMenu(Tracker& tracker) {
    cout << "1. 공부(분당 2점)  2. 운동(분당 3점)  3. 독서(분당 1점 + 보너스 10점)\n";
    int k = readInt("종류: ");
    string title = readLine("제목: ");
    int minutes = readInt("시간(분): ");

    Task* t = nullptr;                // 부모 포인터로 받는다 (다형성)
    if (k == 1) t = new StudyTask(title, minutes);
    else if (k == 2) t = new ExerciseTask(title, minutes);
    else if (k == 3) t = new ReadingTask(title, minutes);
    else throw invalid_argument("1~3 중에서 골라 주세요.");

    tracker.addTask(t);
    cout << "추가했어요: " << t->describe() << "\n";
}

void completeMenu(Tracker& tracker) {
    if (tracker.taskCount() == 0 || tracker.petCount() == 0) {
        cout << "할 일과 펫이 둘 다 있어야 해요.\n";
        return;
    }
    tracker.showTasks();
    int ti = readInt("완료한 할 일 번호: ") - 1;     // 사용자는 1부터, 배열은 0부터
    tracker.showPets();
    int pi = readInt("경험치를 받을 펫 번호: ") - 1;
    cout << tracker.completeTask(ti, pi);
}

void printMenu(const Tracker& tracker) {
    cout << "\n===== Study Pet Tracker  (" << tracker.getDay() << "일째, 연속 "
         << tracker.getStreak() << "일) =====\n"
         << "1. 펫 입양        2. 할 일 추가     3. 할 일 완료\n"
         << "4. 펫 목록/말하기  5. 펫 순위        6. 하루 넘기기\n"
         << "7. 통계           8. 저장           9. 불러오기\n"
         << "0. 종료(자동 저장)\n";
}

int main() {
    Tracker tracker;
    Storage storage("pets.txt");

    if (storage.load(tracker))
        cout << "저장된 데이터를 불러왔어요.\n";

    int choice = -1;
    while (choice != 0) {
        printMenu(tracker);
        choice = readInt("선택: ");

        try {                          // 아래 동작 중 예외가 생기면 catch에서 처리한다
            switch (choice) {
                case 1: adoptMenu(tracker); break;
                case 2: addTaskMenu(tracker); break;
                case 3: completeMenu(tracker); break;
                case 4: tracker.showPets(); break;
                case 5: tracker.ranking(); break;
                case 6: cout << tracker.nextDay(); break;
                case 7: cout << tracker.stats(); break;
                case 8:
                    cout << (storage.save(tracker) ? "저장했어요.\n" : "저장에 실패했어요.\n");
                    break;
                case 9:
                    cout << (storage.load(tracker) ? "불러왔어요.\n" : "저장된 파일이 없어요.\n");
                    break;
                case 0: break;
                default: cout << "없는 메뉴예요.\n";
            }
        } catch (const exception& e) {    // invalid_argument, out_of_range, logic_error 모두 exception의 자식
            cout << "오류: " << e.what() << "\n";
        }
    }

    storage.save(tracker);
    cout << "저장하고 종료해요. 또 만나요!\n";
    return 0;
}