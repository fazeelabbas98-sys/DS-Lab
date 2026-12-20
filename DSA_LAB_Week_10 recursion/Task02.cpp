
#include <iostream>
using namespace std;

bool isPalindrome(string str, int start, int end) {

    if (start >= end) {
        return true;
    }

    if (str[start] != str[end]) {
        return false;
    }

    return isPalindrome(str, start + 1, end - 1);
}

int main() {
    string str = "madam";

    if (isPalindrome(str, 0, str.length() - 1)) {
        cout << "String is Palindrome";
    }
    else {
        cout << "String is Not Palindrome";
    }

    return 0;
}
