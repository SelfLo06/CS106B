/*
 * CS106B Section Handout Test Harness: Section 4
 * ----------------------------------------------
 * These problems have been galvanized from years of
 * section handouts that have been worked on by numerous
 * instructors and TA's. Codified for Qt and Ed by Neel
 * Kishnani for Winter 2022.
 *
 * A huge thank you to Keith Schwarz and Julie Zelenski
 * for creating an amazing testing harness!
 */

#include <iostream>
#include <string>
#include "testing/SimpleTest.h"
#include "testing/TextUtils.h"
#include "set.h"
#include "strlib.h"
using namespace std;

/*
 * Function: isElementSpellable
 * -----------------------------
 * Write a function that accepts as input a string and a Set<string>
 * containing all element symbols (stored with the proper
 * capitalization), then returns whether that string can be
 * written using only element symbols.
 */

// bool isE(const string& text, const Set<string>& symbols,int index, string& result) {
//     if (index == text.size()) return true;

//     string one = toUpperCase(text.substr(index,1));
//     bool oneCase = false;
//     if (symbols.contains(one)) {
//         oneCase = isE(text, symbols, index + 1, result);
//     }

//     if (index < text.size() - 1) {
//         string two = one + toLowerCase(text.substr(index + 1,1));
//         bool twoCase = false;

//         if (symbols.contains(two)) {
//            twoCase = isE(text,symbols, index + 2, result);
//         }

//         return oneCase || twoCase;
//     }

//     return oneCase;
// }
// 辅助函数，用于检查字符串是否以symbol开头
bool startsWithElement(const string& word, const string& symbol) {
    return startsWith(toLowerCase(word), toLowerCase(symbol));
}

bool isElementSpellable(const string& text, const Set<string>& symbols,string& result) {
    //return isE(text, symbols, 0, result);
    if (text == "") {
        result = "";
        return true;
    }

    for (string symbol : symbols) {
        if (startsWithElement(text,symbol)) {
            if (isElementSpellable(text.substr(symbol.length()), symbols, result)) {
                // 仅当确认了下一步也能匹配时才把当前的symbol加到字符串最开头，这样只有最终找到了一条可以完整转换字符串的路径时才会开始生成字符串
                result += symbol;
                return true;
            }
        }
    }
    return false;
}


// 辅助函数：将候选字符串格式化为元素符号的样式
// 例如："c" -> "C", "li" -> "Li"
string formatSymbol(string s) {
    if (s.length() == 0) {
        return "";
    }
    s[0] = toupper(s[0]);
    if (s.length() > 1) {
        for (int i = 1; i < s.length(); i++) {
            s[i] = tolower(s[i]);
        }
    }
    return s;
}

// 带有记忆化的递归辅助函数
string findLongestApproximation(const string& text, const Set<string>& symbols, Map<string, string>& memo) {
    // 1. 基本情况：如果文本为空，无法再构成任何符号，返回空串
    if (text.empty()) {
        return "";
    }

    // 2. 记忆化检查：如果这个子问题已经解决过，直接返回之前的结果
    if (memo.containsKey(text)) {
        return memo[text];
    }

    // --- 递归探索 ---
    // 我们有多种选择，目标是找到能产生最长结果的那个

    // 选择一：跳过当前字符
    // 这是我们的保底方案，结果是对字符串的剩余部分进行递归
    string bestResult = findLongestApproximation(text.substr(1), symbols, memo);

    // 选择二：尝试使用第一个字符组成一个符号
    string candidate1 = formatSymbol(text.substr(0, 1));
    if (symbols.contains(candidate1)) {
        // 如果它是一个有效的符号，计算这个选择能产生的结果
        string result = candidate1 + findLongestApproximation(text.substr(1), symbols, memo);
        // 如果这个结果比我们目前找到的最佳结果要长，就更新它
        if (result.length() > bestResult.length()) {
            bestResult = result;
        }
    }

    // 选择三：如果字符串长度足够，尝试用前两个字符组成一个符号
    if (text.length() >= 2) {
        string candidate2 = formatSymbol(text.substr(0, 2));
        if (symbols.contains(candidate2)) {
            // 如果它是一个有效的符号，计算这个选择能产生的结果
            string result = candidate2 + findLongestApproximation(text.substr(2), symbols, memo);
            // 同样，如果结果更优，就更新
            if (result.length() > bestResult.length()) {
                bestResult = result;
            }
        }
    }

    // 3. 记忆化存储：在返回结果之前，将当前子问题的解存入 memo 中
    memo[text] = bestResult;
    return bestResult;
}

// 用户调用的主函数
string closestApproximationTo(const string& text, const Set<string>& symbols) {
    // 创建一个 Map 用于记忆化
    Map<string, string> memo;
    // 调用递归辅助函数，开始解决问题
    return findLongestApproximation(text, symbols, memo);
}

/* * * * * Provided Tests Below This Point * * * * */

PROVIDED_TEST("Provided Test: Verify that the solution works on examples from the handout.") {
  Set<string> symbols = {
    "H", "He", "Li", "Be", "B",
    "C", "N", "O", "F", "Ne", "Na",
    "Mg", "Al", "Si", "P", "S", "Cl",
    "Ar", "K", "Ca", "Sc", "Ti", "V",
    "Cr", "Mn", "Fe", "Co", "Ni",
    "Cu", "Zn", "Ga", "Ge", "As",
    "Se", "Br", "Kr", "Rb", "Sr",
    "Y", "Zr", "Nb", "Mo", "Tc",
    "Ru", "Rh", "Pd", "Ag", "Cd",
    "In", "Sn", "Sb", "Te", "I",
    "Xe", "Cs", "Ba", "La", "Ce",
    "Pr", "Nd", "Pm", "Sm", "Eu",
    "Gd", "Tb", "Dy", "Ho", "Er",
    "Tm", "Yb", "Lu", "Hf", "Ta",
    "W", "Re", "Os", "Ir", "Pt",
    "Au", "Hg", "Tl", "Pb",
    "Bi", "Po", "At", "Rn", "Fr",
    "Ra", "Ac", "Th", "Pa", "U",
    "Np", "Pu", "Am", "Cm", "Bk",
    "Cf", "Es", "Fm", "Md", "No",
    "Lr", "Rf", "Db", "Sg", "Bh",
    "Hs", "Mt", "Ds", "Rg", "Cn",
    "Nh", "Fl", "Mc", "Lv", "Ts",
    "Og"
  };
    string res;
  EXPECT_EQUAL(isElementSpellable("feline", symbols,res), true);
  EXPECT_EQUAL(isElementSpellable("interesting", symbols,res), false);
  EXPECT_EQUAL(isElementSpellable("CHeMoWIZrDy", symbols,res), true);
}

/* * * * * Provided Tests Below This Point * * * * */

STUDENT_TEST("Test closestApproximationTo with handout examples and edge cases.") {
    Set<string> symbols = {
        "H", "He", "Li", "Be", "B",
        "C", "N", "O", "F", "Ne", "Na",
        "Mg", "Al", "Si", "P", "S", "Cl",
        "Ar", "K", "Ca", "Sc", "Ti", "V",
        "Cr", "Mn", "Fe", "Co", "Ni",
        "Cu", "Zn", "Ga", "Ge", "As",
        "Se", "Br", "Kr", "Rb", "Sr",
        "Y", "Zr", "Nb", "Mo", "Tc",
        "Ru", "Rh", "Pd", "Ag", "Cd",
        "In", "Sn", "Sb", "Te", "I",
        "Xe", "Cs", "Ba", "La", "Ce",
        "Pr", "Nd", "Pm", "Sm", "Eu",
        "Gd", "Tb", "Dy", "Ho", "Er",
        "Tm", "Yb", "Lu", "Hf", "Ta",
        "W", "Re", "Os", "Ir", "Pt",
        "Au", "Hg", "Tl", "Pb",
        "Bi", "Po", "At", "Rn", "Fr",
        "Ra", "Ac", "Th", "Pa", "U",
        "Np", "Pu", "Am", "Cm", "Bk",
        "Cf", "Es", "Fm", "Md", "No",
        "Lr", "Rf", "Db", "Sg", "Bh",
        "Hs", "Mt", "Ds", "Rg", "Cn",
        "Nh", "Fl", "Mc", "Lv", "Ts",
        "Og"
    };

    // Example from the handout: requires skipping letters to find the longest subsequence.
    EXPECT_EQUAL(closestApproximationTo("Chemowizardry", symbols), "CheMoWIZrDy");

    // A word that is fully spellable should be returned fully capitalized.
    EXPECT_EQUAL(closestApproximationTo("feline", symbols), "FeLiNe");

    // Another fully spellable word.
    EXPECT_EQUAL(closestApproximationTo("bacon", symbols), "BaCoN");

    // A test to ensure backtracking finds the longest subsequence, not just the first.
    // "SCaNAl" (length 5) is longer than "ScNAl" (length 4).
    EXPECT_EQUAL(closestApproximationTo("scandal", symbols), "SCaNAl");

    // A word with a good mix of spellable and unspellable parts.
    EXPECT_EQUAL(closestApproximationTo("inspiration", symbols), "InSPirAtION");

    // A word with no spellable elements should return an empty string.
    EXPECT_EQUAL(closestApproximationTo("xyz", symbols), "");

    // An empty input string should result in an empty string.
    EXPECT_EQUAL(closestApproximationTo("", symbols), "");
}
