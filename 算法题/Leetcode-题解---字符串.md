<!-- GFM-TOC -->
* [1. 字符串循环移位包含](#1-字符串循环移位包含)
* [2. 字符串循环移位](#2-字符串循环移位)
* [3. 字符串中单词的翻转](#3-字符串中单词的翻转)
* [4. 两个字符串包含的字符是否完全相同](#4-两个字符串包含的字符是否完全相同)
* [5. 计算一组字符集合可以组成的回文字符串的最大长度](#5-计算一组字符集合可以组成的回文字符串的最大长度)
* [6. 字符串同构](#6-字符串同构)
* [7. 回文子字符串个数](#7-回文子字符串个数)
* [8. 判断一个整数是否是回文数](#8-判断一个整数是否是回文数)
* [9. 统计二进制字符串中连续 1 和连续 0 数量相同的子字符串个数](#9-统计二进制字符串中连续-1-和连续-0-数量相同的子字符串个数)
<!-- GFM-TOC -->


# 1. 字符串循环移位包含

[编程之美 3.1](#)

```html
s1 = AABCD, s2 = CDAA
Return : true
```

给定两个字符串 s1 和 s2，要求判定 s2 是否能够被 s1 做循环移位得到的字符串包含。

s1 进行循环移位的结果是 s1s1 的子字符串，因此只要判断 s2 是否是 s1s1 的子字符串即可。

# 2. 字符串循环移位

[编程之美 2.17](#)

```html
s = "abcd123" k = 3
Return "123abcd"
```

将字符串向右循环移动 k 位。

将 abcd123 中的 abcd 和 123 单独翻转，得到 dcba321，然后对整个字符串进行翻转，得到 123abcd。

# 3. 字符串中单词的翻转

[程序员代码面试指南](#)

```html
s = "I am a student"
Return "student a am I"
```

将每个单词翻转，然后将整个字符串翻转。

# 4. 两个字符串包含的字符是否完全相同

[242. Valid Anagram (Easy)](https://leetcode.com/problems/valid-anagram/description/)

```html
s = "anagram", t = "nagaram", return true.
s = "rat", t = "car", return false.
```

可以用 HashMap 来映射字符与出现次数，然后比较两个字符串出现的字符数量是否相同。

由于本题的字符串只包含 26 个小写字符，因此可以使用长度为 26 的整型数组对字符串出现的字符进行统计，不再使用 HashMap。

```java
public boolean isAnagram(String s, String t) {
    if(s.length() != t.length())
        return false;
    int[] count = new int[26];
    
    for(int i=0;i<s.length();++i){
        count[s.charAt(i)-'a']++;
        count[t.charAt(i)-'a']--;
    }
    
    for(int i=0;i<26;++i){
        if(count[i] != 0)
            return false;
    }
    
    return true;

}
```

# 5. 计算一组字符集合可以组成的回文字符串的最大长度

[409. Longest Palindrome (Easy)](https://leetcode.com/problems/longest-palindrome/description/)

```html
Input : "abccccdd"
Output : 7
Explanation : One longest palindrome that can be built is "dccaccd", whose length is 7.
```

使用长度为 256 的整型数组来统计每个字符出现的个数，每个字符有偶数个可以用来构成回文字符串。

因为回文字符串最中间的那个字符可以单独出现，所以如果有单独的字符就把它放到最中间。

```java
public int longestPalindrome(String s) {
        int[] count = new int[52];
        for(int i=0;i<s.length();++i){
            if(s.charAt(i) >= 'a'){
                count[s.charAt(i)-'a']++;
            }else{
                count[s.charAt(i)-'A'+26]++;
            }
        }
        
        boolean left = false;
        int len = 0;
        for(int i=0;i<52;++i){
            len += count[i]/2;
            if(count[i] % 2 == 1)
                left = true;
        }
        
        len *= 2;
        
        //有单独的字符可以查到最中间，只能插一个
        if(left)
            len++;
        
        return len;
        
    }
```

# 6. 字符串同构

[205. Isomorphic Strings (Easy)](https://leetcode.com/problems/isomorphic-strings/description/)

```html
Given "egg", "add", return true.
Given "foo", "bar", return false.
Given "paper", "title", return true.
```

记录一个字符上次出现的位置，如果两个字符串中的字符上次出现的位置一样，那么就属于同构。

```java
public boolean isIsomorphic(String s, String t) {
    int[] preIndexOfS = new int[256];
    int[] preIndexOfT = new int[256];
    for (int i = 0; i < s.length(); i++) {
        char sc = s.charAt(i), tc = t.charAt(i);
        if (preIndexOfS[sc] != preIndexOfT[tc]) {
            return false;
        }
        preIndexOfS[sc] = i + 1;
        preIndexOfT[tc] = i + 1;
    }
    return true;
}
```

两个map记录两个对应关系，s->t, t->s都满足才是同构的

```java
public boolean isIsomorphic(String s, String t) {
        int[] map = new int[512];
        
        for(int i=0;i<s.length();++i){
            char sc = s.charAt(i);
            char tc = t.charAt(i);
            
            if(map[sc] == 0){
                map[sc] = tc+1;
            }
            
            if(map[tc+256] == 0){
                map[tc+256] = sc+1;
            }
            
            if(map[sc] != tc+1 || map[tc+256] != sc+1)
                return false;
            
        }
        
        return true;
    }
```

# 7.最大回文子串

[5. Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/)

```html
Given a string s, find the longest palindromic substring in s. You may assume that the maximum length of s is 1000.

Example 1:

Input: "babad"
Output: "bab"
Note: "aba" is also a valid answer.
Example 2:

Input: "cbbd"
Output: "bb"
```

## 中心扩展

```java
public String longestPalindrome(String s) {
    if(s == null || s.length() == 0)
        return "";
    
    int maxLen = 1;
    int start = 0;
    
    for(int i=0;i<s.length();++i){
        int len = expand(s, i, i);
        if(maxLen < len){
            maxLen = len;
            start = i-len/2;
        }
        
        len = expand(s, i, i+1);
        if(maxLen < len){
            maxLen = len;
            start = i-len/2+1;
        }
    }
    
    return s.substring(start, start+maxLen);
}

int expand(String s, int l, int r){
    while(l>=0 && r<s.length() && s.charAt(l) == s.charAt(r)){
        l--;
        r++;
    }
    
    return r-l-1;
}
```

## Manacher算法

<div align="center"><img src="https://raw.githubusercontent.com/grandyang/leetcode/master/img/manacher_1.png"></img></div>

算法实际上可以看成动态规划；要求以i为中心的回文串，可以利用与i对称的j的信息；
其中id是现在拓展得最长回文串的中点，mx是这个回文串的最右端点；
如果i在mx范围内，则[i,mx]这个区间是否是回文的，已经在j中计算过了，可以直接拿过来避免重复计算；当然需要限制在mx范围；之后从这个半径基础再进行扩展；

```java
public String longestPalindrome(String s) {
    if(s == null || s.length() == 0)
        return "";
    
    //预处理插入'#'，解决奇偶问题
    char[] pstr = new char[2*s.length()+1];
    pstr[0] = '#';
    for(int i=1;i<=s.length();++i){
        pstr[2*i-1] = s.charAt(i-1);
        pstr[2*i] = '#';
    }
    
    //记录全局最大值
    int maxCenter = 0, maxLen = 0;

    //Manacher算法的关键，当前检测到的回文串最右端点，及其中点
    int mid = 0, maxid = 0;
    
    int[] dp = new int[pstr.length];
    
    for(int i=0;i<pstr.length;++i){

        //已扩展串的范围内，则取对称点的半径做为基础，但是半径不能超过maxid
        if(i < maxid){
            dp[i] = Math.min(dp[2*mid-i], maxid-i);
        }else{
            dp[i] = 1;
        }
        
        //从新值开始扩展
        while(i-dp[i]>=0 && i+dp[i]<pstr.length && pstr[i-dp[i]] == pstr[i+dp[i]])
            dp[i]++;
        
        //更新范围，尽量rangmaxid更大
        if(i+dp[i] > maxid){
            mid = i;
            maxid = i+dp[i];
        }
        
        //记录最优值
        if(maxLen < dp[i]){
            maxLen = dp[i];
            maxCenter = i;
        }
    }
    
    return s.substring((maxCenter-maxLen+1)/2, (maxCenter+maxLen-1)/2);
}
```



# 7. 回文子字符串个数

[647. Palindromic Substrings (Medium)](https://leetcode.com/problems/palindromic-substrings/description/)
 
```html
Input: "aaa"
Output: 6
Explanation: Six palindromic strings: "a", "a", "a", "aa", "aa", "aaa".
```

从字符串的某一位开始，尝试着去扩展子字符串。

```java
private int cnt = 0;

public int countSubstrings(String s) {
    for (int i = 0; i < s.length(); i++) {
        extendSubstrings(s, i, i);     // 奇数长度
        extendSubstrings(s, i, i + 1); // 偶数长度
    }
    return cnt;
}

private void extendSubstrings(String s, int start, int end) {
    while (start >= 0 && end < s.length() && s.charAt(start) == s.charAt(end)) {
        start--;
        end++;
        cnt++;
    }
}
```

# 8. 判断一个整数是否是回文数

[9. Palindrome Number (Easy)](https://leetcode.com/problems/palindrome-number/description/)

要求不能使用额外空间，也就不能将整数转换为字符串进行判断。

将整数分成左右两部分，右边那部分需要转置，然后判断这两部分是否相等。

```java
public boolean isPalindrome(int x) {
    if (x == 0) {
        return true;
    }
    if (x < 0 || x % 10 == 0) {
        return false;
    }
    int right = 0;
    while (x > right) {
        right = right * 10 + x % 10;
        x /= 10;
    }
    return x == right || x == right / 10;
}
```

# 9. 统计二进制字符串中连续 1 和连续 0 数量相同的子字符串个数

[696. Count Binary Substrings (Easy)](https://leetcode.com/problems/count-binary-substrings/description/)

```html
Input: "00110011"
Output: 6
Explanation: There are 6 substrings that have equal number of consecutive 1's and 0's: "0011", "01", "1100", "10", "0011", and "01".
```

```java
public int countBinarySubstrings(String s) {
    int count = 0;
    int last = 0;
    
    int start = 0;
    while(start < s.length()){
        int cus = start;
        while(cus < s.length() && s.charAt(cus) == s.charAt(start)){
            cus++;
        }
        
        count += Math.min(last, cus-start);
        
        last = cus-start;
        start = cus;
    }
    
    return count;
}
```




</br><div align="center">💡 </br></br> 更多精彩内容将发布在公众号 **CyC2018**，公众号提供了该项目的离线阅读版本，后台回复"下载" 即可领取。也提供了一份技术面试复习思维导图，不仅系统整理了面试知识点，而且标注了各个知识点的重要程度，从而帮你理清多而杂的面试知识点，后台回复"资料" 即可领取。我基本是按照这个思维导图来进行复习的，对我拿到了 BAT 头条等 Offer 起到很大的帮助。你们完全可以和我一样根据思维导图上列的知识点来进行复习，就不用看很多不重要的内容，也可以知道哪些内容很重要从而多安排一些复习时间。</div></br>
<div align="center"><img width="180px" src="https://cyc-1256109796.cos.ap-guangzhou.myqcloud.com/%E5%85%AC%E4%BC%97%E5%8F%B7.jpg"></img></div>
