// 串的定长顺序存储结构
#define MAX_STRLEN 256

typedef struct {
    char str[MAX_STRLEN];
    int length;
} StringType;

// 串的联结操作
int StrConcat(StringType *s, const StringType *t) {
    //将串t联结到串s之后，结果仍然保存在s中
    if (s->length + t->length > MAX_STRLEN) return 0; // 联结后长度超出范围
    for (int i = 0; i < t->length; i++) s->str[s->length + i] = t->str[i]; // 串t联结到串s之后
    s->length += t->length; // 修改联结后的串长度
    return 1;
}

// 求子串操作
int SubString(StringType s, int pos, int len, StringType *sub) {
    // 求在s中以位置pos起长度为len的子串
    if (pos < 1 || pos > s.length || len < 0 || len > s.length - pos + 1) return 0; // 参数非法
    sub->length = len; // 求得子串长度
    for (int i = 0, j = pos; j <= len + pos - 1; i++, j++) {
        sub->str[i] = s.str[j - 1]; // 逐个字符复制求得子串
    }
    return 1;
}

// 朴素模式匹配算法（Brute-Force算法）：枚举法（算法实现1）
int IndexString(StringType s, StringType t, int pos) {
    // 采用顺序存储方式存储主串s和模式t
    // 若模式t在主串s中从第pos位置开始有匹配的子串，返回位置，否则返回-1
    int k = pos - 1;
    int j = 0;
    char *p = s.str + pos - 1; // 顺序存放时第pos位置的下标值为pos-1
    char *q = t.str; // 初始匹配位置设置
    while (k < s.length && j < t.length) {
        if (*p == *q) {
            p++;
            q++;
            k++;
            j++;
        } else {
            // 重新设置匹配位置
            k = k - j + 1;
            j = 0;
            p = s.str + k;
            q = t.str;
        }
    }
    if (j == t.length) return k - t.length; // 匹配，返回位置
    return -1; // 不匹配，返回-1
}

// 朴素模式匹配算法（Brute-Force算法）：枚举法（算法实现2）
int Index_BF(const char *S, const char *T) {
    // S为主串，T为模式，串的第0个位置存放串长度，串采用顺序存储结构
    int i = 1, j = 1; // 从第一个位置开始比较
    while (i <= S[0] && j <= T[0]) {
        if (S[i] == T[j]) {
            ++i;
            ++j; // 继续比较后继字符
        } else {
            i = i - j + 2;
            j = 1; // 指针后退重新开始匹配
        }
    }
    if (j > T[0]) return i - T[0]; // 返回与模式第一字符相等的字符在主串中的序号
    return 0; // 匹配不成功
}

// 求next数组
void GetNext(const char *T, int next[]) {
    int j = 1, k = 0;
    next[1] = 0;
    while (j < T[0]) {
        if (k == 0 || T[j] == T[k]) {
            j++;
            k++;
            next[j] = k; // 继续比较后继字符
        }
        //表示模式串向右移动；原来是k=k-j+2；现在k不回溯了，k只要回溯到next[k]就可以了
        else k = next[k];
    }
}

// KMP算法——改进的模式匹配算法
int Index_KMP(const char *S, const char *T) {
    // S为主串T为模式，串的第0个位置存放串长度，串采用顺序存储结构
    int i = 1, j = 1; // 从第一个位置开始比较
    int next[MAX_STRLEN];
    GetNext(T, next); // 求得模式串T的next函数值并存入数组next中
    while (i <= S[0] && j <= T[0]) {
        if (S[i] == T[j]) {
            ++i;
            ++j; // 继续比较后继字符
        } else j = next[j]; // 模式串向右移
    }
    if (j > T[0]) return i - T[0]; // 返回与模式第一个字符相等的字符在主串中的序号
    return 0; // 匹配不成功
}
