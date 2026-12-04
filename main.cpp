#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

chrono::steady_clock::time_point t1;
void startTime() {
    t1 = chrono::steady_clock::now();
}

long long endTime() {
    auto t2 = chrono::steady_clock::now();
    return chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count();
}

bool isWordChar(char c) {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9');
}

bool isDigitCh(char c) {
    return c >= '0' && c <= '9';
}

bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool isPunct(char c) {
    return c == '.' || c == ',' || c == '!' || c == '?' || c == ';' || c == ':';
}

char toUp(char c) {
    if (c >= 'a' && c <= 'z') return (char)(c - 'a' + 'A');
    return c;
}

char toLow(char c) {
    if (c >= 'A' && c <= 'Z') return (char)(c - 'A' + 'a');
    return c;
}

bool hasDigit(const string& w) {
    for (char c : w) {
        if (isDigitCh(c)) return true;
    }
    return false;
}

bool hasLetter(const string& w) {
    for (char c : w) {
        if (isLetter(c)) return true;
    }
    return false;
}

bool lessWord(const string& a, const string& b) {
    int i = 0;
    while (i < (int)a.length() && i < (int)b.length()) {
        char x = toLow(a[i]);
        char y = toLow(b[i]);
        if (x != y) return x < y;
        i++;
    }
    return a.length() < b.length();
}

bool hasRepeatedLetters(const string& word) {
    for (int i = 0; i < (int)word.length(); i++) {
        for (int j = i + 1; j < (int)word.length(); j++) {
            if (isLetter(word[i]) && toLow(word[i]) == toLow(word[j])) return true;
        }
    }
    return false;
}

bool firstLetterRepeats(const string& word) {
    if (word.length() == 0 || !isLetter(word[0])) return false;
    for (int j = 1; j < (int)word.length(); j++) {
        if (toLow(word[j]) == toLow(word[0])) return true;
    }
    return false;
}

string readText() {
    cout << "Ввод: 1 -- с клавиатуры, 2 -- из файла: ";
    int mode;
    cin >> mode;

    string text = "";
    if (mode == 2) {
        string name;
        cout << "Имя файла: ";
        cin >> name;
        ifstream f(name.c_str());
        if (!f) {
            cout << "Не удалось открыть файл" << endl;
            return "";
        }
        char c;
        while (f.get(c)) {
            text += c;
        }
    } else {
        cout << "Введите строку:" << endl;
        getline(cin >> ws, text);
    }
    return text;
}

vector<string> splitWords(const string& s) {
    vector<string> words;
    string cur = "";

    for (char c : s) {
        if (isWordChar(c)) {
            cur += c;
        } else if (cur.length() > 0) {
            words.push_back(cur);
            cur = "";
        }
    }
    if (cur.length() > 0) {
        words.push_back(cur);
    }
    return words;
}

string removeExtraSpaces(const string& s) {
    string res = "";
    int n = s.length();
    int i = 0;

    while (i < n && s[i] == ' ') {
        i++;
    }

    while (i < n) {
        if (s[i] == ' ') {
            while (i < n && s[i] == ' ') {
                i++;
            }
            if (i < n && s[i] != '.') {
                res += ' ';
            }
        } else {
            res += s[i];
            i++;
        }
    }
    return res;
}

string removeExtraPunct(const string& s) {
    string res = "";
    int n = s.length();
    int i = 0;

    while (i < n) {
        if (isPunct(s[i])) {
            int j = i;
            while (j < n && isPunct(s[j])) {
                j++;
            }
            if (j - i == 3 && s[i] == '.' && s[i + 1] == '.' && s[i + 2] == '.') {
                res += "...";
            } else {
                res += s[i];
            }
            i = j;
        } else {
            res += s[i];
            i++;
        }
    }
    return res;
}

string fixCase(const string& s) {
    string res = "";
    int n = s.length();
    int i = 0;

    while (i < n) {
        if (isWordChar(s[i])) {
            int j = i;
            while (j < n && isWordChar(s[j])) {
                j++;
            }
            if (s[i] >= 'a' && s[i] <= 'z') {
                res += toUp(s[i]);
                for (int k = i + 1; k < j; k++) {
                    res += toLow(s[k]);
                }
            } else {
                for (int k = i; k < j; k++) {
                    res += s[k];
                }
            }
            i = j;
        } else {
            res += s[i];
            i++;
        }
    }
    return res;
}

string editText(const string& s) {
    return fixCase(removeExtraPunct(removeExtraSpaces(s)));
}

vector<string> reverseWords(const vector<string>& w) {
    vector<string> res;
    for (int i = (int)w.size() - 1; i >= 0; i--) {
        res.push_back(w[i]);
    }
    return res;
}

vector<string> sortWords(const vector<string>& w) {
    vector<string> res = w;
    int n = res.size();

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {
            if (lessWord(res[j + 1], res[j])) {
                string temp = res[j];
                res[j] = res[j + 1];
                res[j + 1] = temp;
                swapped = true;
            }
        }

        if (!swapped) {
            break;
        }
    }
    return res;
}

vector<string> wordsWithoutDigits(const vector<string>& w) {
    vector<string> res;
    for (auto word : w) {
        if (!hasDigit(word)) res.push_back(word);
    }
    return res;
}

vector<string> wordsWithRepeatedLetters(const vector<string>& w) {
    vector<string> res;
    for (auto word : w) {
        if (hasRepeatedLetters(word)) res.push_back(word);
    }
    return res;
}

vector<string> wordsFirstLetterRepeats(const vector<string>& w) {
    vector<string> res;
    for (auto word : w) {
        if (firstLetterRepeats(word)) res.push_back(word);
    }
    return res;
}

vector<string> groupWords(const vector<string>& w) {
    vector<string> res;
    for (auto word : w) {
        if (hasLetter(word) && !hasDigit(word)) res.push_back(word);
    }
    for (auto word : w) {
        if (hasDigit(word) && !hasLetter(word)) res.push_back(word);
    }
    for (auto word : w) {
        if (hasLetter(word) && hasDigit(word)) res.push_back(word);
    }
    return res;
}

vector<string> capitalizeFirst(const vector<string>& w) {
    vector<string> res = w;
    for (auto& word : res) {
        if (word.length() > 0) {
            word[0] = toUp(word[0]);
        }
    }
    return res;
}

vector<int> wordLengths(const vector<string>& w) {
    vector<int> res;
    for (auto word : w) {
        res.push_back(word.length());
    }
    return res;
}

vector<string> removeChars(const vector<string>& w) {
    cout << "Какие буквы/цифры удалить (одной строкой, например a5z): ";
    string del;
    getline(cin >> ws, del);
    vector<string> res;
    for (auto word : w) {
        string t = "";
        for (char c : word) {
            bool drop = false;
            for (char d : del) {
                if (c == d) {
                    drop = true;
                    break;
                }
            }
            if (!drop) {
                t += c;
            }
        }
        res.push_back(t);
    }
    return res;
}

vector<string> digitsToLetters(const vector<string>& w) {
    vector<string> res = w;
    for (auto& word : res) {
        for (char& c : word) {
            if (c >= '1' && c <= '9') {
                c = (char)('a' + (c - '1'));
            }
        }
    }
    return res;
}

vector<string> digitsToEnd(const vector<string>& w) {
    vector<string> res = w;
    for (auto& word : res) {
        string letters = "";
        string digits = "";
        for (char c : word) {
            if (isDigitCh(c)) digits += c;
            else letters += c;
        }
        word = letters + digits;
    }
    return res;
}

void printVertical(const vector<string>& w) {
    for (auto word : w) {
        for (char c : word) {
            cout << c << endl;
        }
        cout << endl;
    }
}

void printColumns(const vector<string>& w) {
    int n = w.size();
    int cols = (n <= 20) ? 2 : 3;
    int rows = (n + cols - 1) / cols;

    int width = 0;
    for (auto word : w) {
        if ((int)word.length() > width) {
            width = word.length();
        }
    }

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int idx = c * rows + r;
            if (idx >= n) continue;

            for (int k = (int)w[idx].length(); k < width; k++) {
                cout << ' ';
            }
            cout << w[idx] << "   ";
        }
        cout << endl;
    }
}

vector<int> searchLinear(const string& text, const string& pattern) {
    vector<int> res;
    int textLen = text.length();
    int patternLen = pattern.length();

    for (int i = 0; i + patternLen <= textLen; i++) {
        int j = 0;
        while (j < patternLen && text[i + j] == pattern[j]) {
            j++;
        }
        if (j == patternLen) {
            res.push_back(i);
        }
    }
    return res;
}

vector<int> buildPrefixTable(const string& pattern) {
    int patternLen = pattern.length();
    vector<int> prefix(patternLen, 0);

    for (int i = 1; i < patternLen; i++) {
        int len = prefix[i - 1];
        while (len > 0 && pattern[i] != pattern[len]) {
            len = prefix[len - 1];
        }
        if (pattern[i] == pattern[len]) {
            len++;
        }
        prefix[i] = len;
    }
    return prefix;
}

vector<int> searchKMP(const string& text, const string& pattern) {
    vector<int> res;
    int textLen = text.length();
    int patternLen = pattern.length();

    vector<int> prefix = buildPrefixTable(pattern);

    int m = 0;
    for (int i = 0; i < textLen; i++) {
        while (m > 0 && text[i] != pattern[m]) {
            m = prefix[m - 1];
        }
        if (text[i] == pattern[m]) {
            m++;
        }
        if (m == patternLen) {
            res.push_back(i - patternLen + 1);
            m = prefix[m - 1];
        }
    }
    return res;
}

vector<int> buildBadCharTable(const string& pattern) {
    vector<int> badChar(256, -1);
    for (int i = 0; i < (int)pattern.size(); i++) {
        badChar[(unsigned char)pattern[i]] = i;
    }
    return badChar;
}

vector<int> searchBM(const string& text, const string& pattern) {
    vector<int> res;
    int textLen = text.size();
    int patternLen = pattern.size();

    vector<int> badChar = buildBadCharTable(pattern);

    int j = 0;
    while (j + patternLen <= textLen) {
        int pos = patternLen - 1;
        while (pos >= 0 && pattern[pos] == text[j + pos]) {
            pos--;
        }

        if (pos < 0) {
            res.push_back(j);
            if (j + patternLen < textLen) {
                j += patternLen - badChar[(unsigned char)text[j + patternLen]];
            } else {
                j += 1;
            }
        } else {
            j += max(1, pos - badChar[(unsigned char)text[j + pos]]);
        }
    }
    return res;
}

void substringSearch(const vector<string>& w) {
    const int REPEAT = 100;

    string pattern;
    int copies;
    cout << "Введите подстроку: ";
    getline(cin >> ws, pattern);
    cout << "Сколько раз повторить текст: ";
    cin >> copies;

    if (pattern.empty()) {
        cout << "Подстрока пустая!" << endl;
        return;
    }

    string text = "";
    for (int i = 0; i < copies; i++) {
        for (auto word : w) {
            text += word + " ";
        }
    }

    vector<int> linearPos, kmpPos, bmPos;
    long long ns;

    startTime();
    for (int i = 0; i < REPEAT; i++) {
        linearPos = searchLinear(text, pattern);
    }
    ns = endTime() / REPEAT;
    cout << "Линейный поиск: " << ns << " нс" << endl;

    startTime();
    for (int i = 0; i < REPEAT; i++) {
        kmpPos = searchKMP(text, pattern);
    }
    ns = endTime() / REPEAT;
    cout << "КМП: " << ns << " нс" << endl;

    startTime();
    for (int i = 0; i < REPEAT; i++) {
        bmPos = searchBM(text, pattern);
    }
    ns = endTime() / REPEAT;
    cout << "Бойер-Мур: " << ns << " нс" << endl;

    if (linearPos != kmpPos || kmpPos != bmPos) {
        cout << "ОШИБКА: результаты не совпадают!" << endl;
        return;
    }

    cout << "Найдено: " << linearPos.size() << ", позиции: ";
    for (int i = 0; i < (int)linearPos.size() && i < 20; i++) {
        cout << linearPos[i] << " ";
    }
    cout << endl;
}

void isPalindrome(const string& text) {
    int left = 0;
    int right = (int)text.length() - 1;
    bool res = true;

    while (left < right) {
        if (!isWordChar(text[left])) {
            left++;
        } else if (!isWordChar(text[right])) {
            right--;
        } else {
            if (toLow(text[left]) != toLow(text[right])) {
                res = false;
                break;
            }
            left++;
            right--;
        }
    }

    cout << (res ? "true" : "false") << endl;
}

void printWords(const vector<string>& w) {
    if (w.empty()) {
        cout << "(таких слов нет)" << endl;
        return;
    }
    for (auto word : w) {
        cout << word << " ";
    }
    cout << endl;
}

void printWords(const vector<int>& w) {
    if (w.empty()) {
        cout << "(таких слов нет)" << endl;
        return;
    }
    for (auto word : w) {
        cout << word << " ";
    }
    cout << endl;
}

void printMenu() {
    cout << "1. Отредактированный текст\n"
         << "2. Слова в обратном порядке\n"
         << "3. Слова по алфавиту\n"
         << "4. Слова без цифр\n"
         << "5. Слова с одинаковыми буквами\n"
         << "6. Слова, где первая буква встречается ещё раз\n"
         << "7. Сначала только буквы, затем только цифры, затем смешанные\n"
         << "8. Первая буква - прописная\n"
         << "9. Количество символов в каждом слове\n"
         << "10. Удалить заданные буквы/цифры\n"
         << "11. Цифры -> буквы (1->a, ..., 9->i)\n"
         << "12. Цифры в конец слов\n"
         << "13. Слова вертикально\n"
         << "14. Слова в колонки (выравнивание вправо)\n"
         << "15. Поиск подстроки (линейный, КМП, Бойер-Мур)\n"
         << "16. Индивидуальное задание: проверка палиндрома\n"
         << "0. Выход\n"
         << "Выбор: ";
}

int main() {
    setlocale(LC_ALL, ".UTF-8");

    string text = readText();
    vector<string> words = splitWords(text);

    while (cin) {
        printMenu();
        int choice;
        cin >> choice;
        switch (choice) {
            case 1:  cout << editText(text) << "\n"; break;
            case 2:  printWords(reverseWords(words)); break;
            case 3:  printWords(sortWords(words)); break;
            case 4:  printWords(wordsWithoutDigits(words)); break;
            case 5:  printWords(wordsWithRepeatedLetters(words)); break;
            case 6:  printWords(wordsFirstLetterRepeats(words)); break;
            case 7:  printWords(groupWords(words)); break;
            case 8:  printWords(capitalizeFirst(words)); break;
            case 9:  printWords(wordLengths(words)); break;
            case 10: printWords(removeChars(words)); break;
            case 11: printWords(digitsToLetters(words)); break;
            case 12: printWords(digitsToEnd(words)); break;
            case 13: printVertical(words); break;
            case 14: printColumns(words); break;
            case 15: substringSearch(words); break;
            case 16: isPalindrome(text); break;
            case 0: return 0;
            default: cout << "Нет такого пункта\n";
        }
    }
}