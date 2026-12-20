

/*  ■ 엑셀 넘버링
    a = 1, z = 26, aa = 26 + 1, zz = 26^2 + 26 aaa = 26^2 + 26 + 1 로, 
    0 을 나타내는 수으면서도 zz + 1 == aaa, zzz + 1 = aaaa 로 연속한 수가 안성된다.

    공식으로는, 
    abcd = a * 26^3 + b * 26^2 + c * 26 + d
    이다.

    string -> num 는 크게 코드를 보다시피 어렵지 않다.
    
    하지만 num -> string 에서 주의해야할 게 있는데,
    %26 으로 구할 때, z == 26 이기에, 26^n + ... _ ? * 26 + z 
    일시, %26 == 0 이 된다. 이 경우 min 차수는 반드시 z이며, -= 26 을 해줘야 한다.
    만약 -=26 을 하지 않는다면, 다음(더 높은 차수) 알파벳이 a였다면, b 가 된다.
*/



#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>




typedef unsigned long long uint64;
typedef uint64 number;


number toNumber(const char* num)
{
    number mul = 1;
    for (int i = 0; num[i + 1]; ++i) 
    {
        mul *= 26;
    }

    number out = 0;
    for (int i = 0; num[i]; ++i)
    {
        out += (num[i] - 'a' + 1) * mul;
        mul /= 26;
    }
    
    return out;
}

char* toString(number num)
{
    number mul = 26;
    number sum = 26;
    int n = 1;

    while (true)
    {
        if (num <= sum) break;

        mul *= 26;
        sum += mul;
        ++n;
    }


    char* out = (char*)malloc((n + 1) * sizeof(char)); 
    out[n] = 0;

    for (int i = n - 1; i >= 0; --i)
    {
        if (num % 26 == 0)
        {
            out[i] = 'z';
            num -= 26;
        }
        else
        {
            out[i] = (num % 26) + 'a' - 1;
        }

        num /= 26;
    }

    return out;
}

int cmp(const void* va, const void* vb)
{
    return *(number*)va >= *(number*)vb;
}


char* solution(long long n, const char* bans_c[], size_t bans_len) 
{
    number* bans = (number*)malloc(bans_len * sizeof(number));
    for (int i = 0; i < bans_len; ++i)
    {
        bans[i] = toNumber(bans_c[i]);
    }

    qsort(bans, bans_len, sizeof(number), cmp);
    for (int i = 0; 
        i < bans_len && bans[i] <= n; 
        ++i, ++n) {}


    return toString(n);
}