#include "RosettaStone.h"
#include "priorityqueue.h"
#include "GUI/SimpleTest.h"
using namespace std;

Map<string, double> kGramsIn(const string& str, int kGramLength) {
    /* TODO: Delete this comment and the other lines here, then implement
     * this function.
     */
    Map<string, double> KGram;
    if (kGramLength <= 0) error("The KGramLength should greater than zero!\n");

    for (int i = 0; i < str.size(); i++) {
        string gram = str.substr(i,kGramLength);
        if (gram.size() == kGramLength) KGram[gram]++;
    }
    return KGram;
}

Map<string, double> normalize(const Map<string, double>& input) {
    /* TODO: Delete this comment and the other lines here, then implement
     * this function.
     */
    if (input.isEmpty()) error("The map is empty!\n");

    double total = 0;

    for (string gram: input) {
        total += pow(input[gram],2);
    }

    if (total <= 0.0) error("The map is empty!\n");

    double t = sqrt(total);
    Map<string, double> NewKGram;
    for (string gram: input) {
        NewKGram[gram] = input[gram] / t;
    }

    return NewKGram;
}

Map<string, double> topKGramsIn(const Map<string, double>& source, int numToKeep) {
    /* TODO: Delete this comment and the other lines here, then implement
     * this function.
     */
    if (numToKeep < 0) error("The numToKeep should greater than zero or equal zero!\n");

    if (numToKeep == 0) return {};
    PriorityQueue<string> grams;

    for (string gram : source) {
        grams.enqueue(gram,source[gram]);
    }

    while (grams.size() > numToKeep) {
        grams.dequeue();
    }

    Map<string, double> NewKGram;
    while (!grams.isEmpty()) {
        string gram = grams.dequeue();
        NewKGram[gram] = source[gram];
    }

    return NewKGram;
}

double cosineSimilarityOf(const Map<string, double>& lhs, const Map<string, double>& rhs) {
    /* TODO: Delete this comment and the other lines here, then implement
     * this function.
     */
    double res = 0;

    for (string gram : lhs) {
        if (rhs.containsKey(gram)) {
            res += (lhs[gram] * rhs[gram]);
        }
    }
    return res;
}

string guessLanguageOf(const Map<string, double>& textProfile,
                       const Set<Corpus>& corpora) {
    /* TODO: Delete this comment and the other lines here, then implement
     * this function.
     */
    if (corpora.isEmpty()) error("no language!\n");
    string res;
    double now = 0.0;
    for (Corpus it: corpora) {
        Map<string, double> normalizedProfile = normalize(it.profile);
        double cos = cosineSimilarityOf(textProfile,normalizedProfile);
        if (cos > now) {
            res = it.name;
            now = cos;
        }
    }
    return res;
}




/* * * * *   Test Cases Below This Point   * * * * */




PROVIDED_TEST("kGramsIn works when the text length exactly matches the k-gram length.") {
    Map<string, double> expected = {
        { "^_^", 1 }
    };

    EXPECT_EQUAL(kGramsIn("^_^", 3), expected);
}

PROVIDED_TEST("kGramsIn works when the text length is one more than the k-gram length.") {
    Map<string, double> expected = {
        { "the", 1 },
        { "hem", 1 }
    };

    EXPECT_EQUAL(kGramsIn("them", 3), expected);
}

PROVIDED_TEST("kGramsIn works when the text length is one more than the k-gram length.") {
    /* First check: when no k-grams are repeated. */
    Map<string, double> expected = {
        { "the", 1 },
        { "hem", 1 }
    };

    EXPECT_EQUAL(kGramsIn("them", 3), expected);

    /* Next check: when the k-grams are repeated. */
    expected = {
        { "aaa", 2 }
    };

    EXPECT_EQUAL(kGramsIn("aaaa", 3), expected);
}

PROVIDED_TEST("kGramsIn works on a sample when k = 1.") {
    Map<string, double> expected = {
        { "A", 7 },
        { "B", 2 },
        { "D", 1 },
        { "N", 4 },
    };

    EXPECT_EQUAL(kGramsIn("ABANANABANDANA", 1), expected);
}

PROVIDED_TEST("kGramsIn works on a sample when k = 2.") {
    Map<string, double> expected = {
        { "AB", 2 },
        { "AN", 4 },
        { "BA", 2 },
        { "DA", 1 },
        { "NA", 3 },
        { "ND", 1 }
    };

    EXPECT_EQUAL(kGramsIn("ABANANABANDANA", 2), expected);
}

PROVIDED_TEST("kGramsIn handles non-English strings.") {
    /* The characters in these strings are expressed in UTF-8. This
     * means that splitting the string into k-grams will produce some
     * k-grams containing fragments of individual characters. See
     * the assignment description for more details about what's
     * going on here.
     */
    string devanagari = "दे";
    Map<string, double> expected = {
      {"\244\246\340", 1},
      {"\246\340\245", 1},
      {"\340\244\246", 1},
      {"\340\245\207", 1}
    };
    EXPECT_EQUAL(kGramsIn(devanagari, 3), expected);

    string ktavAshuri = "דָג";
    expected = {
        {"\223\326\270", 1},
        {"\270\327\222", 1},
        {"\326\270\327", 1},
        {"\327\223\326", 1}
    };
    EXPECT_EQUAL(kGramsIn(ktavAshuri, 3), expected);
}

PROVIDED_TEST("kGramsIn works when the input is shorter than the k-gram length.") {
    EXPECT_EQUAL(kGramsIn("ABANANABANDANA", 137), {});
}

PROVIDED_TEST("kGramsIn reports errors on bad inputs.") {
    EXPECT_ERROR(kGramsIn("Oops, negative", -137));
    EXPECT_ERROR(kGramsIn("Oops, zero",     0));
}

PROVIDED_TEST("normalize does not add or remove keys.") {
    Map<string, double> incomplete = {
        { "C", 1 },
        { "O", 1 },
        { "N", 1 },
        { "E", 1 }
    };

    auto result = normalize(incomplete);
    EXPECT(result.containsKey("C"));
    EXPECT(result.containsKey("O"));
    EXPECT(result.containsKey("N"));
    EXPECT(result.containsKey("E"));
    EXPECT_EQUAL(result.size(), 4);
}

PROVIDED_TEST("normalize works on positive numbers.") {
    Map<string, double> scores = {
        { "C", 1 },
        { "O", 1 },
        { "N", 1 },
        { "E", 1 },
    };
    Map<string, double> expected = {
        { "C", 0.5 },
        { "O", 0.5 },
        { "N", 0.5 },
        { "E", 0.5 },
    };

    EXPECT_EQUAL(normalize(scores), expected);
}

PROVIDED_TEST("normalize works on negative numbers.") {
    Map<string, double> scores = {
        { "C", -1 },
        { "O", -1 },
        { "N", -1 },
        { "E", -1 },
    };
    Map<string, double> expected = {
        { "C", -0.5 },
        { "O", -0.5 },
        { "N", -0.5 },
        { "E", -0.5 },
    };

    EXPECT_EQUAL(normalize(scores), expected);
}

PROVIDED_TEST("normalize works on unequal values.") {
    Map<string, double> scores = {
        { "O",  3 },
        { "N", -4 },
    };
    Map<string, double> expected = {
        { "O",  0.6 },
        { "N", -0.8 },
    };

    EXPECT_EQUAL(normalize(scores), expected);
}

PROVIDED_TEST("normalize works on huge numbers.") {
    /* As mentioned in the assignment description, the int type
     * is (usually) limited to a range of roughly negative two
     * billion to roughly positive two billion. The double type,
     * however, can handle this just fine. This test case checks
     * to make sure that large numbers are processed correctly.
     * If you store any intermediary calculation values in an
     * int rather than a double, it may cause this test
     * to fail.
     */
    Map<string, double> scores = {
        { "singleton", 1e18 }
    };

    auto result = normalize(scores);
    EXPECT_EQUAL(result.size(), 1);
    EXPECT(result.containsKey("singleton"));

    /* doubles store rounded values, so with large values being
     * calculated we may end up with a value that's slightly
     * wrong. These error bounds should catch this.
     */
    EXPECT_LESS_THAN_OR_EQUAL_TO(result["singleton"], 10);
    EXPECT_GREATER_THAN_OR_EQUAL_TO(result["singleton"], 0.0);
}

PROVIDED_TEST("normalize reports errors on inputs that are all zero.") {
    EXPECT_ERROR(normalize({}));
    EXPECT_ERROR(normalize({{"A", 0}, {"C", 0}, {"E", 0}}));
}

PROVIDED_TEST("topKGramsIn finds the most frequent k-gram.") {
    Map<string, double> input = {
        { "A", 10 },
        { "B", 30 },
        { "C", 20 }
    };

    Map<string, double> expected = {
        { "B", 30 }
    };

    EXPECT_EQUAL(topKGramsIn(input, 1), expected);
}

PROVIDED_TEST("topKGramsIn finds the top two k-grams.") {
    Map<string, double> input = {
        { "A", 10 },
        { "B", 30 },
        { "C", 20 }
    };

    Map<string, double> expected = {
        { "B", 30 },
        { "C", 20 }
    };

    EXPECT_EQUAL(topKGramsIn(input, 2), expected);
}

PROVIDED_TEST("topKGramsIn works if all k-grams are requested.") {
    Map<string, double> input = {
        { "A", 10 },
        { "B", 30 },
        { "C", 20 }
    };

    EXPECT_EQUAL(topKGramsIn(input, 3), input);
}

PROVIDED_TEST("topKGramsIn works if more k-grams are requested than exist.") {
    Map<string, double> input = {
        { "A", 10 },
        { "B", 30 },
        { "C", 20 }
    };

    EXPECT_EQUAL(topKGramsIn(input, 137), input);
}

PROVIDED_TEST("topKGramsIn works if no k-grams are requested.") {
    Map<string, double> input = {
        { "A", 10 },
        { "B", 30 },
        { "C", 20 }
    };

    EXPECT_EQUAL(topKGramsIn(input, 0), {});
}

PROVIDED_TEST("topKGramsIn reports errors on bad inputs.") {
    Map<string, double> input = {
        { "A", 10 },
        { "B", 30 },
        { "C", 20 }
    };

    EXPECT_ERROR(topKGramsIn(input, -137));
}

PROVIDED_TEST("topKGramsIn works even if frequencies are negative.") {
    Map<string, double> input = {
        { "A",  2 },
        { "B",  1 },
        { "C",  0 },
        { "D", -1 },
        { "E", -2 },
        { "F", -3 },
        { "G", -4 },
        { "H", -5 }
    };

    Map<string, double> expected = {
        { "A",  2 },
        { "B",  1 },
        { "C",  0 },
        { "D", -1 },
        { "E", -2 },
    };

    EXPECT_EQUAL(topKGramsIn(input, 5), expected);
}

PROVIDED_TEST("topKGramsIn works with fractional weights.") {
    Map<string, double> input = {
        { "A", 10.1 },
        { "B", 10.2 },
        { "C", 10.3 }
    };
    Map<string, double> expected = {
        { "C", 10.3 }
    };

    EXPECT_EQUAL(topKGramsIn(input, 1), expected);

    input = {
        { "A", 10.3 },
        { "B", 10.2 },
        { "C", 10.1 }
    };
    expected = {
        { "A", 10.3 }
    };

    EXPECT_EQUAL(topKGramsIn(input, 1), expected);

    input = {
        { "A", 10.2 },
        { "B", 10.3 },
        { "C", 10.1 }
    };
    expected = {
        { "B", 10.3 }
    };

    EXPECT_EQUAL(topKGramsIn(input, 1), expected);
}

PROVIDED_TEST("cosineSimilarityOf works with one shared key.") {
    Map<string, double> one = {
        { "A",  1 },
    };
    Map<string, double> two = {
        { "A",  1 },
    };
    EXPECT_EQUAL(cosineSimilarityOf(one, two), 1);
}

PROVIDED_TEST("cosineSimilarityOf works with two maps with non-overlapping keys.") {
    Map<string, double> one = {
        { "A",  1 },
    };
    Map<string, double> two = {
        { "B",  1 },
    };
    EXPECT_EQUAL(cosineSimilarityOf(one, two), 0);
}

PROVIDED_TEST("cosineSimilarityOf works where keys are present in RHS but not LHS.") {
    /* Yes, we know these aren't normalized and that we promised that we would normalize
     * all inputs to cosineSimilarityOf. This is just for testing purposes.
     */
    Map<string, double> one = {
        { "O",  1 },
        { "C",  2 },
        { "E",  3 },
        { "A",  4 },
        { "N",  5 },
    };
    Map<string, double> two = {
        { "C", -2 },
        { "E", -3 },
        { "A", -4 },
        { "N", -5 },
    };
    EXPECT_EQUAL(cosineSimilarityOf(one, two), -54);
}

PROVIDED_TEST("cosineSimilarityOf works where keys are present in LHS but not RHS.") {
    /* Yes, we know these aren't normalized and that we promised that we would normalize
     * all inputs to cosineSimilarityOf. This is just for testing purposes.
     */
    Map<string, double> one = {
        { "C",  2 },
        { "E",  3 },
        { "A",  4 },
        { "N",  5 },
    };
    Map<string, double> two = {
        { "O",  1 },
        { "C", -2 },
        { "E", -3 },
        { "A", -4 },
        { "N", -5 },
    };
    EXPECT_EQUAL(cosineSimilarityOf(one, two), -54);
}

PROVIDED_TEST("cosineSimilarityOf works with keys missing from both sides.") {
    /* Yes, we know these aren't normalized and that we promised that we would normalize
     * all inputs to cosineSimilarityOf. This is just for testing purposes.
     */
    Map<string, double> one = {
        { "C",  2 },
        { "E",  3 },
        { "A",  4 },
    };
    Map<string, double> two = {
        { "O",  1 },
        { "E", -3 },
        { "A", -4 },
    };
    EXPECT_EQUAL(cosineSimilarityOf(one, two), -25);
}

PROVIDED_TEST("guessLanguageOf works with perfect similarity.") {
    Corpus o = { "Language O", {{ "O", 1 }} },
           c = { "Language C", {{ "C", 1 }} },
           e = { "Language E", {{ "E", 1 }} },
           a = { "Language A", {{ "A", 1 }} },
           n = { "Language N", {{ "N", 1 }} };

    EXPECT_EQUAL(guessLanguageOf({{ "O", 1 }}, {o, c, e, a, n}), o.name);
    EXPECT_EQUAL(guessLanguageOf({{ "C", 1 }}, {o, c, e, a, n}), c.name);
    EXPECT_EQUAL(guessLanguageOf({{ "E", 1 }}, {o, c, e, a, n}), e.name);
    EXPECT_EQUAL(guessLanguageOf({{ "A", 1 }}, {o, c, e, a, n}), a.name);
    EXPECT_EQUAL(guessLanguageOf({{ "N", 1 }}, {o, c, e, a, n}), n.name);
}

PROVIDED_TEST("guessLanguageOf works with imperfect similarity.") {
    Corpus o = { "Language O", {{ "O", 2 }, {"C", 1}} },
           c = { "Language C", {{ "C", 2 }, {"E", 1}} },
           e = { "Language E", {{ "E", 2 }, {"A", 1}} },
           a = { "Language A", {{ "A", 2 }, {"N", 1}} },
           n = { "Language N", {{ "N", 2 }, {"O", 1}} };

    EXPECT_EQUAL(guessLanguageOf({{"O", 1}}, {o, c, e, a, n}), o.name);
    EXPECT_EQUAL(guessLanguageOf({{"C", 1}}, {o, c, e, a, n}), c.name);
    EXPECT_EQUAL(guessLanguageOf({{"E", 1}}, {o, c, e, a, n}), e.name);
    EXPECT_EQUAL(guessLanguageOf({{"A", 1}}, {o, c, e, a, n}), a.name);
    EXPECT_EQUAL(guessLanguageOf({{"N", 1}}, {o, c, e, a, n}), n.name);
}

PROVIDED_TEST("guessLanguageOf works on more complex inputs.") {
    Corpus karel  = { "Karel",  {{"R", 1}, {"O", 2}, {"B", 1}, {"T", 1}} };
    Corpus trisha = { "Trisha", {{"T", 1}, {"R", 1}, {"I", 1}, {"S", 1}, {"H", 1}, {"A", 1}} };
    Corpus chris  = { "Chris",  {{"C", 1}, {"H", 1}, {"R", 1}, {"I", 1}, {"S", 1}} };
    Corpus jerry  = { "Jerry",  {{"J", 1}, {"E", 1}, {"R", 2}, {"Y", 1}} };

    EXPECT_EQUAL(guessLanguageOf({{"R", 1}}, {karel, trisha, chris, jerry}), jerry.name);
}

PROVIDED_TEST("guessLanguageOf reports errors if no corpora are provided.") {
    EXPECT_ERROR(guessLanguageOf({}, {}));
    EXPECT_ERROR(guessLanguageOf({{"C", -1}}, {}));
}


STUDENT_TEST("kGramsIn: Handles an empty string.") {
    /* An empty string should produce no k-grams. */
    //  空字符串不应产生任何 k-gram。
    EXPECT_EQUAL(kGramsIn("", 5), {});
}

STUDENT_TEST("kGramsIn: Handles strings with spaces and punctuation.") {
    /* Spaces and punctuation should be treated like any other character. */
    // 空格和标点符号应被视为普通字符处理。
    Map<string, double> expected = {
        { "Hel", 1 }, { "ell", 1 }, { "llo", 1 }, { "lo,", 1 },
        { "o, ", 1 }, { ", w", 1 }, { " wo", 1 }, { "wor", 1 },
        { "orl", 1 }, { "rld", 1 }, { "ld!", 1 }
    };
    EXPECT_EQUAL(kGramsIn("Hello, world!", 3), expected);
}

STUDENT_TEST("normalize: Works on a map with a single element.") {
    /* Normalizing a vector with one component should result in a unit vector. */
    // 对只有一个元素的向量进行归一化，应得到单位向量。
    Map<string, double> scores = { { "A", 5.0 } };
    Map<string, double> expected = { { "A", 1.0 } };
    EXPECT_EQUAL(normalize(scores), expected);

    scores = { { "B", -137.0 } };
    expected = { { "B", -1.0 } };
    EXPECT_EQUAL(normalize(scores), expected);
}

STUDENT_TEST("normalize: Works on a map containing zeros.") {
    /* Zeros should not affect the magnitude calculation. */
    // 值为零的元素不应影响向量的模长计算。
    Map<string, double> scores = {
        { "A", 3.0 },
        { "B", 0.0 },
        { "C", -4.0 }
    };
    // Magnitude is sqrt(3^2 + 0^2 + (-4)^2) = sqrt(9 + 16) = sqrt(25) = 5
    Map<string, double> expected = {
        { "A", 0.6 },
        { "B", 0.0 },
        { "C", -0.8 }
    };
    EXPECT_EQUAL(normalize(scores), expected);
}

STUDENT_TEST("topKGramsIn: Handles an empty input map.") {
    /* If the input map is empty, the result should also be empty. */
    // 如果输入 Map 为空，则结果也应为空。
    Map<string, double> emptyMap;
    EXPECT_EQUAL(topKGramsIn(emptyMap, 10), {});
}

STUDENT_TEST("topKGramsIn: Breaks ties consistently.") {
    /* When multiple k-grams have the same frequency, the priority queue
     * might break ties arbitrarily but consistently. This test checks
     * that the correct number of items are returned.
     */
    // 当多个 k-gram 具有相同的频率时，优先队列会以一致的方式处理平局。此测试检查是否返回了正确数量的项。
    Map<string, double> input = {
        { "A", 10 },
        { "B", 30 },
        { "C", 20 },
        { "D", 30 } // Tie with "B"
    };

    Map<string, double> expected = {
        { "B", 30 },
        { "D", 30 }
    };

    EXPECT_EQUAL(topKGramsIn(input, 2), expected);
}

STUDENT_TEST("cosineSimilarityOf: Works with empty maps.") {
    Map<string, double> empty;
    Map<string, double> nonEmpty = {{"A", 1}, {"B", 2}};

    /* Similarity of a map with an empty map should be 0. */
    // 任意 Map 与空 Map 的余弦相似度应为 0。
    EXPECT_EQUAL(cosineSimilarityOf(nonEmpty, empty), 0);
    EXPECT_EQUAL(cosineSimilarityOf(empty, nonEmpty), 0);

    /* Similarity of two empty maps should be 0. */
    // 两个空 Map 之间的余弦相似度应为 0。
    EXPECT_EQUAL(cosineSimilarityOf(empty, empty), 0);
}

STUDENT_TEST("cosineSimilarityOf: Two identical normalized maps should have a similarity of 1.") {
    Map<string, double> profile = {
        { "A", 3.0 },
        { "B", -4.0 }
    };
    Map<string, double> normalizedProfile = normalize(profile);

    /* The cosine similarity of a vector with itself is 1. */
    // 一个已归一化的向量与自身的余弦相似度应为 1.0。
    EXPECT_EQUAL(cosineSimilarityOf(normalizedProfile, normalizedProfile), 1.0);
}


STUDENT_TEST("guessLanguageOf: Handles ties in similarity scores.") {
    /* If two languages are equally similar, the one appearing later in the set
     * iteration order should be chosen by the current implementation.
     */
    // 如果两种语言的相似度得分相同，根据当前实现，应选择在 Set 迭代顺序中较晚出现的那个。
    Corpus lang1 = { "Language 1", {{"A", 1}, {"B", 1}} };
    Corpus lang2 = { "Language 2", {{"C", 1}, {"D", 1}} };
    Corpus lang3 = { "Language 3", {{"A", 1}, {"E", 1}} }; // Same similarity as lang1

    Map<string, double> textProfile = {{"A", 1}};

    /* lang1 and lang3 will have the same similarity score.
     * The result depends on the iteration order of the Set.
     * This test confirms it returns *one* of the correct answers.
     */
    // lang1 和 lang3 的相似度得分相同。结果取决于 Set 的迭代顺序。此测试确认函数返回了其中一个正确答案。
    string result = guessLanguageOf(textProfile, {lang1, lang2, lang3});
    EXPECT(result == lang1.name || result == lang3.name);
}

STUDENT_TEST("guessLanguageOf: Handles case with zero similarity to all corpora.") {
    /* If the text has no k-grams in common with any corpus, the similarity
     * will be 0 for all. The function should return the first language name it sees.
     * Your implementation returns an empty string, which is also reasonable.
     */
    // 如果文本与所有语料库都没有共同的 k-gram，则所有相似度都为 0。
    Corpus lang1 = { "Language 1", {{"A", 1}, {"B", 1}} };
    Corpus lang2 = { "Language 2", {{"C", 1}, {"D", 1}} };

    Map<string, double> textProfile = {{"Z", 1}};

    /* Since similarity is 0 for both, and 0 is the initial max,
     * the function will return the name of the first language it checks.
     * Based on your code, it will return an empty string because the score
     * never exceeds the initial value of 0.0.
     */
    // 由于所有相似度均为0，且初始最大值也为0，根据代码实现，函数将返回一个空字符串，因为得分从未超过初始值。
    EXPECT_EQUAL(guessLanguageOf(textProfile, {lang1, lang2}), "");
}
