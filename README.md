# Quera – Mission (ماموریت)

[English](#english) | [فارسی](#فارسی)

---

## English

### Problem

There are `n` safe positions numbered `1..n`. The first plan is a permutation `a`: the person at position `i` moves to `a_i`. The second plan `b` is only partly known: each `b_i` is either `-1` (unknown) or a number in `1..n`, and no number appears twice.

The two plans must commute: running `a` then `b` must give the same result as running `b` then `a`, which means

```
a[b[i]] = b[a[i]]   for every 1 ≤ i ≤ n
```

Fill in the unknown values of `b` so that it becomes a permutation satisfying this condition. Among all valid choices, print the **lexicographically smallest** one, or `NO` if none exists.

**Input**
- Line 1: `t`, the number of test cases.
- For each test case: `n`, then the `n` values of `a`, then the `n` values of `b`.

Constraints: `1 ≤ t ≤ 10^4`, `1 ≤ n ≤ 2·10^5`, the sum of `n` over all tests is at most `2·10^5`.

**Output**
- For each test case, print `YES` followed by the smallest valid `b` on the next line, or `NO`.

**Limits:** 1 s, 256 MB.

### Example

Two of the official test cases:

Input:
```
2
4
2 1 4 3
-1 -1 4 -1
4
2 1 4 3
3 1 -1 -1
```
Output:
```
YES
1 2 4 3
NO
```
In the first case, the known values and the commuting condition fix the rest of `b`. In the second, the known values contradict the condition.

### Solution idea

If `b` sends `x` to `y`, the condition forces it to send `a(x)` to `a(y)`, `a(a(x))` to `a(a(y))`, and so on. So `b` maps each **cycle** of `a` onto a cycle of the **same length**, as a rotation:

```
b(c[j]) = d[(j + shift) mod L]
```

Conversely, any one-to-one pairing of cycles with equal lengths, with any shift per cycle, gives a valid `b`.

1. Split `a` into cycles. Scanning starts in increasing order, so each cycle starts at its smallest element.
2. Every known `b_i` fixes the target cycle and the shift of `i`'s cycle. The answer is `NO` if the lengths differ, two known values disagree, or two cycles need the same target.
3. Process the remaining cycles in increasing order of their smallest element `i`. `b_i` can be any element of any free cycle with the same length, so map `i` to the smallest such element. The number of free sources and free targets of each length is always equal, so this never gets stuck, and fixing the smallest open position first gives the lexicographic minimum.

### Complexity

- Time: `O(n log n)` per test (ordered sets of free cycles)
- Memory: `O(n)`

### Build and run

```bash
g++ -O2 -std=c++17 -o main main.cpp
./main < input.txt
```

---

## فارسی

[English](#english)

### صورت مسئله

`n` موقعیت امن با شماره‌های `1` تا `n` داریم. برنامه‌ی اول یک جایگشت `a` است: فردی که در موقعیت `i` است، به موقعیت `a_i` می‌رود. برنامه‌ی دوم `b` فقط تا حدی مشخص است: هر `b_i` یا `-1` (نامشخص) است یا عددی بین `1` تا `n`، و هیچ عددی دو بار نیامده.

دو برنامه باید جابه‌جاپذیر باشند: اجرای `a` و بعد `b` باید همان نتیجه‌ی اجرای `b` و بعد `a` را بدهد، یعنی

```
a[b[i]] = b[a[i]]   برای هر 1 ≤ i ≤ n
```

مقادیر نامشخص `b` را طوری پر کنید که `b` جایگشتی با این شرط شود. از بین همه‌ی حالت‌های معتبر، **کوچک‌ترین از نظر لغت‌نامه‌ای** را چاپ کنید. اگر هیچ حالتی وجود نداشت، `NO` چاپ کنید.

**ورودی**
- خط اول: `t`، تعداد تست‌ها.
- برای هر تست: `n`، سپس `n` مقدار `a` و سپس `n` مقدار `b`.

محدودیت‌ها: `1 ≤ t ≤ 10^4` و `1 ≤ n ≤ 2·10^5`. مجموع `n` در همه‌ی تست‌ها حداکثر `2·10^5` است.

**خروجی**
- برای هر تست، `YES` و در خط بعد کوچک‌ترین `b` معتبر، یا `NO`.

**محدودیت‌ها:** ۱ ثانیه، ۲۵۶ مگابایت.

### مثال

دو تا از تست‌های نمونه‌ی رسمی:

ورودی:
```
2
4
2 1 4 3
-1 -1 4 -1
4
2 1 4 3
3 1 -1 -1
```
خروجی:
```
YES
1 2 4 3
NO
```
در تست اول، مقادیر مشخص و شرط جابه‌جاپذیری بقیه‌ی `b` را تعیین می‌کنند. در تست دوم، مقادیر مشخص با شرط تناقض دارند.

### ایده‌ی حل

اگر `b` عنصر `x` را به `y` ببرد، شرط مجبورش می‌کند `a(x)` را به `a(y)` و `a(a(x))` را به `a(a(y))` ببرد و همین‌طور ادامه دهد. پس `b` هر **دور** `a` را به‌صورت یک چرخش روی دوری با **همان طول** می‌برد:

```
b(c[j]) = d[(j + shift) mod L]
```

برعکس، هر جفت‌کردن یک‌به‌یکِ دورهای هم‌طول، با هر مقدار چرخش برای هر دور، یک `b` معتبر می‌دهد.

۱. `a` را به دورهایش تجزیه می‌کنیم. چون پیمایش از اعداد کوچک‌تر شروع می‌شود، هر دور با کوچک‌ترین عضوش شروع می‌شود.

۲. هر `b_i` مشخص، دور مقصد و مقدار چرخشِ دورِ `i` را تعیین می‌کند. اگر طول‌ها فرق کند، دو مقدار مشخص با هم نخوانند، یا دو دور یک مقصد بخواهند، جواب `NO` است.

۳. دورهای باقی‌مانده را به ترتیب کوچک‌ترین عضوشان (`i`) پردازش می‌کنیم. `b_i` می‌تواند هر عضوی از هر دور آزادِ هم‌طول باشد، پس `i` را به کوچک‌ترین چنین عضوی می‌بریم. تعداد مبدأها و مقصدهای آزاد در هر طول همیشه برابر است، پس این روش هیچ‌وقت گیر نمی‌کند. چون اول کوچک‌ترین موقعیت باز را تعیین می‌کنیم، نتیجه کوچک‌ترین جواب لغت‌نامه‌ای است.

### پیچیدگی

- زمان: `O(n log n)` برای هر تست (مجموعه‌های مرتب از دورهای آزاد)
- حافظه: `O(n)`

### کامپایل و اجرا

```bash
g++ -O2 -std=c++17 -o main main.cpp
./main < input.txt
```
