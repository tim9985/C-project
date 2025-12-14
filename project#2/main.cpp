#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib> 
#include "StudentList.h" 
#include "StudentNode.h" 

using namespace std;

// #define DEBUG_MEMORY 

#ifdef DEBUG_MEMORY
void printMemoryAddress(StudentNode* node, const string& msg); 
#endif

int main(int argc, char* argv[])
{
    
    string filename = argv[1]; 
    
    StudentList list;

    list.LoadFromFile(filename);

    string input;
    while (true) {
        cout << "\n명령을 입력하세요 (L, I, D, Q): ";
        
        if (!(cin >> input)) {
            break; 
        }

        if (input == "L" || input == "l") {
            list.printList();

        } else if (input == "I" || input == "i") {
            int stuID;
            string teamID;
            string name;

            cout << "회원 정보를(학번 팀ID 이름) 입력하세요: ";
            
            if (!(cin >> stuID >> teamID)) {
                cout << "입력 오류" << endl; 
                cin.clear(); 
                string dummy;
                getline(cin, dummy); // 버퍼 비우기
                continue;
            }

            char c;
            while (cin.peek() != EOF && cin.peek() != '\n' && isspace(cin.peek())) {
                 cin.get(c);
            }
            
            if (!getline(cin, name) || name.empty()) {
                cout << "입력 오류: 이름을 입력해야 합니다" << endl; // cout 사용
                continue;
            }

            StudentNode* newStu = new StudentNode(stuID, name, teamID, nullptr);
#ifdef DEBUG_MEMORY
            printMemoryAddress(newStu, "New StudentNode (I command)");
#endif
            list.addStudent(newStu);
            cout << "회원 " << name << " (" << stuID << ")을 추가했습니다." << endl; 
            

        } else if (input == "D" || input == "d") {
            int stuID;
            
            cout << "삭제할 회원의 학번을 입력하세요: ";
            if (!(cin >> stuID)) {
                cout << "입력 오류: 학번 입력 실패" << endl; 
                cin.clear(); 
                string dummy;
                getline(cin, dummy);
                continue;
            }
            
            list.removeStuByStuID(stuID);

        } else if (input == "Q" || input == "q") {
            cout << "종료합니다..." << endl; 
            break; 

        } else {
            cout << "알 수 없는 명령어입니다. (L, I, D, Q 중 선택)" << endl;
        }
    }

    list.SaveToFile(filename);
    
    return 0;
}