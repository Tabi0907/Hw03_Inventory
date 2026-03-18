
#include <iostream>
#include <string>

using namespace std;

//  Item 클래스
class Item {
public:
    Item() : name_(""), price_(0) {}
    Item(string name, int price) : name_(name), price_(price) {}

    // 정보출력 멤버함수
    void PrintInfo() const {
        cout << "[이름: " << name_ << ", 가격: " << price_ << "G]" << endl;
    }

private:
    string name_;
    int price_;
};

//  Inventory 템플릿 클래스
template <typename T>
class Inventory {
private:
    T* pItems_;     // 동적 배열 포인터
    int capacity_;  // 최대 공간 크기
    int size_;      // 현재 실제 아이템 개수

public:
    // 용량 0 이하 보정
    Inventory(int capacity = 10) {
        if (capacity <= 0) capacity_ = 1;
        else capacity_ = capacity;

        size_ = 0;
        pItems_ = new T[capacity_]; // 힙 메모리 할당
    }

    // 소멸자 메모리 해제 및 nullptr 초기화
    ~Inventory() {
        if (pItems_ != nullptr) {
            delete[] pItems_;
            pItems_ = nullptr;
        }
    }

    //  아이템 추가
    void AddItem(const T& item) {
        if (size_ < capacity_) {
            pItems_[size_] = item;
            size_++;
            cout << "=> 추가 성공!" << endl;
        }
        else {
            cout << "=> 인벤토리가 꽉 찼습니다!" << endl;
        }
    }

    // 마지막 아이템 제거
    void RemoveLastItem() {
        if (size_ > 0) {
            size_--;
            cout << "=> 마지막 아이템을 제거했습니다." << endl;
        }
        else {
            cout << "=> 인벤토리가 비어있습니다." << endl;
        }
    }

    int GetSize() const { return size_; }
    int GetCapacity() const { return capacity_; }

    //  출력 
    void PrintAllItems() const {
        if (size_ == 0) {
            cout << "비어있음" << endl;
            return;
        }
        for (int i = 0; i < size_; i++) {
            pItems_[i].PrintInfo();
        }
    }
};


// 메인 함수

int main() {
    int inputCap;
    cout << "인벤토리 최대 용량 입력: ";
    if (!(cin >> inputCap)) inputCap = 10;

    Inventory<Item> myInven(inputCap);

    int menu = 0;
    while (true) {
        cout << "\n[1]추가 [2]제거 [3]목록출력 [4]상태조회 [5]종료\n선택: ";

        // 메뉴 입력 숫자 아닐 때
        if (!(cin >> menu)) {
            cin.clear();
            cin.ignore(100, '\n');
            continue;
        }

        if (menu == 1) {
            string name;
            int price;
            cout << "아이템 이름: ";
            cin.ignore(); 
            getline(cin, name); 
            cout << "아이템 가격: ";
            cin >> price;
            myInven.AddItem(Item(name, price));
        }
        else if (menu == 2) {
            myInven.RemoveLastItem();
        }
        else if (menu == 3) {
            myInven.PrintAllItems();
        }
        else if (menu == 4) {
            cout << "현재 개수: " << myInven.GetSize() << " / 최대: " << myInven.GetCapacity() << endl;
        }
        else if (menu == 5) {
            break;
        }
    }
    return 0;
}