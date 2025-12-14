
#include <iostream>
#include <string> // 테스트 정답 비교를 위해 std::string 임시 사용 (제출X)
#include "MyString.h"

using namespace std;

// --- 테스트 헬퍼 ---
int test_count = 0;
int pass_count = 0;

// 테스트 결과를 예쁘게 출력하는 헬퍼 함수
template<typename T, typename U>
void printTest(const char* testName, T result, U expected) {
    test_count++;
    bool passed = (result == expected);
    if (passed) {
        pass_count++;
        cout << "[PASS] ";
    } else {
        cout << "[FAIL] ";
    }
    
    cout << testName << endl;
    
    if (!passed) {
        cout << "       Expected: " << expected << endl;
        cout << "       Got: " << result << endl;
    }
}

// bool 값 전용 헬퍼
void printTest(const char* testName, bool result) {
    test_count++;
    if (result) {
        pass_count++;
        cout << "[PASS] " << testName << endl;
    } else {
        cout << "[FAIL] " << testName << endl;
    }
}
// --- 테스트 헬퍼 끝 ---


int main() {
    cout << "========================================" << endl;
    cout << "           MyString 클래스 테스트" << endl;
    cout << "========================================" << endl;

    // 1. 기본 생성자 및 상태 함수
    cout << "\n--- 1. 기본 기능 (생성자, 상태) ---" << endl;
    MyString s1;
    printTest("Default Constructor: isEmpty()", s1.isEmpty());
    printTest("Default Constructor: length()", s1.length(), 0);
    printTest("Default Constructor: getCapacity()", s1.getCapacity(), 8); [cite: 28]

    // 2. char* 생성자 및 대입
    cout << "\n--- 2. char* 생성자 및 대입 ---" << endl;
    MyString s2("Hello"); [cite: 46]
    printTest("char* Constructor: length()", s2.length(), 5);
    printTest("char* Constructor: isEmpty()", s2.isEmpty() == false);
    printTest("char* Constructor: Value", s2, "Hello");

    // 3. 복사 생성자
    MyString s3(s2); [cite: 29]
    printTest("Copy Constructor: Value", s3, "Hello");
    printTest("Copy Constructor: length()", s3.length(), 5);
    s2 = "World"; // s2를 변경
    printTest("Deep Copy Check (s3)", s3, "Hello"); // s3는 안 바뀌어야 함
    printTest("Deep Copy Check (s2)", s2, "World"); // s2는 바뀌어야 함

    // 4. 대입 연산자 (=)
    cout << "\n--- 3. 대입 연산자 (=) ---" << endl;
    s1 = s3; // MyString 대입
    printTest("MyString operator=: Value", s1, "Hello");
    s1 = "Test"; // char* 대입 [cite: 49]
    printTest("char* operator=: Value", s1, "Test");
    s1 = s1; // 자기 자신 대입
    printTest("Self-Assignment Check", s1, "Test");

    // 5. 덧셈 연산자 (+)
    cout << "\n--- 4. 덧셈 연산자 (+) ---" << endl;
    MyString s4 = MyString("Hello") + " " + MyString("World"); [cite: 52, 53]
    printTest("operator+ (MyString + char* + MyString)", s4, "Hello World");
    printTest("operator+ (Originals intact)", MyString("Hello") == "Hello");

    // 6. += 및 append
    cout << "\n--- 5. += 및 append ---" << endl;
    MyString s5("Start");
    s5 += " Middle"; [cite: 70]
    printTest("operator+=(char*)", s5, "Start Middle");
    s5.append(MyString(" End")); [cite: 71]
    printTest("append(MyString)", s5, "Start Middle End");
    // 용량 증가 테스트
    s5 = "1234567"; // cap: 8, size: 7
    s5 += "8"; // cap: 8, size: 8 (꽉 참) -> resize() 되어야 함
    s5 += "9"; // cap: 16, size: 9
    printTest("+= Resize Check (length)", s5.length(), 9);
    printTest("+= Resize Check (value)", s5, "123456789");
    printTest("+= Resize Check (capacity)", s5.getCapacity() >= 9);

    // 7. 비교 연산자 (==, !=, <, >, <=, >=)
    cout << "\n--- 6. 비교 연산자 ---" << endl;
    printTest("operator== (true)", MyString("abc") == "abc"); [cite: 56]
    printTest("operator== (false)", MyString("abc") == "abcd" == false);
    printTest("operator!= (true)", MyString("abc") != "def"); [cite: 56]
    printTest("operator!= (false)", MyString("abc") != "abc" == false);
    printTest("operator< (true)", MyString("apple") < "banana"); [cite: 73]
    printTest("operator> (true)", MyString("zebra") > "apple"); [cite: 74]
    printTest("operator<= (true)", MyString("test") <= "test"); [cite: 73]
    printTest("operator>= (true)", MyString("test") >= "test"); [cite: 74]

    // 8. 접근자 (at, [])
    cout << "\n--- 7. 접근자 (at, []) ---" << endl;
    MyString s6("0123456789");
    printTest("at(1)", s6.at(1), '1');
    printTest("operator[](5)", s6[5], '5');
    s6[0] = 'X';
    printTest("operator[] (write)", s6, "X123456789");
    
    // 9. find, substr
    cout << "\n--- 8. find, substr ---" << endl;
    MyString s7("one two three two one");
    printTest("find(char*, 0)", s7.find("two", 0), 4); [cite: 58]
    printTest("find(char*, 5)", s7.find("two", 5), 14);
    printTest("find(MyString)", s7.find(MyString("one")), 0);
    printTest("find (not found)", s7.find("four"), -1); [cite: 57]
    printTest("find (empty)", s7.find(""), 0);
    printTest("find (pos > size)", s7.find("one", 100), -1); [cite: 60]

    MyString s8 = s7.substr(4, 3); [cite: 61]
    printTest("substr(4, 3)", s8, "two");
    printTest("substr(pos + len > size)", s7.substr(14, 100), "two one"); [cite: 64]
    printTest("substr(pos < 0)", s7.substr(-3, 3), "one"); [cite: 63]
    printTest("substr(pos > size)", s7.substr(100, 3), ""); [cite: 63]
    
    // 10. 수정자 (insert, erase, replace, clear)
    cout << "\n--- 9. 수정자 (insert, erase, replace) ---" << endl;
    MyString s9("This is test.");
    s9.insert(8, "a "); [cite: 80]
    printTest("insert(8, \"a \")", s9, "This is a test.");
    s9.erase(5, 3); [cite: 84]
    printTest("erase(5, 3)", s9, "This a test.");
    s9.replace(7, 4, "string"); [cite: 82]
    printTest("replace(7, 4, \"string\")", s9, "This a string.");
    s9.clear();
    printTest("clear()", s9.isEmpty());

    // 11. 일반 함수 (stoi)
    cout << "\n--- 10. 일반 함수 (stoi) ---" << endl;
    // ❗️ stoi 컴파일 오류를 피하기 위해 MyString()으로 감싸서 호출
    printTest("stoi(\"123\")", stoi(MyString("123")), 123); [cite: 85]
    printTest("stoi(\"123ab456\", 0, 10)", stoi(MyString("123ab456"), 0, 10), 123); [cite: 87]
    printTest("stoi(\"123ab\", 3, 16)", stoi(MyString("123ab"), 3, 16), 171); [cite: 87]
    printTest("stoi(\"-123defg\")", stoi(MyString("-123defg")), 0); [cite: 87]
    printTest("stoi(\"ff\", 0, 16)", stoi(MyString("ff"), 0, 16), 255);
    
    // 12. 입출력 (수동 테스트)
    cout << "\n--- 11. 입출력 (수동 테스트) ---" << endl;
    cout << "---------------------------------" << endl;
    cout << ">> \"Hello World\"를 입력하세요: ";
    MyString input_s;
    cin >> input_s; [cite: 41]
    cout << "<< operator>> 결과: \"" << input_s << "\"" << endl;
    printTest("operator>> (Hello)", input_s, "Hello");

    // cin 버퍼 비우기 (operator>>에서 남은 '\n' 제거)
    char c;
    while(cin.get(c) && c != '\n'); 

    cout << "\n>> \"This is a test line\"을 입력하고 Enter: ";
    getline(cin, input_s); [cite: 42]
    cout << "<< getline 결과: \"" << input_s << "\"" << endl;
    printTest("getline", input_s, "This is a test line");
    cout << "---------------------------------" << endl;


    cout << "\n========================================" << endl;
    cout << "           테스트 결과 요약" << endl;
    cout << "  Total: " << test_count << " | Passed: " << pass_count 
         << " | Failed: " << (test_count - pass_count) << endl;
    cout << "========================================" << endl;

    return 0;
}