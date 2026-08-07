# Quick Select 教程：把第 k 大 / 第 k 小彻底讲明白

## 第一部分：Quick Select 到底是干什么的

一句最朴素的话：

**Quick Select 就是：不把整个数组排好序，只把“第 k 大”或者“第 k 小”那个数找出来。**

比如：

- 你有数组 `nums = [7, 2, 1, 6, 8, 5, 3, 4]`
- 你想找第 `2` 大
- 你其实不关心整个数组最后是不是完全有序
- 你只关心那个答案到底是谁

这就是 Quick Select 想干的事。

它和 quick sort 的关系很近。

你可以把它理解成：

- **quick sort**：每次找一个 `pivot`，分完左右以后，**左边继续排，右边也继续排**
- **quick select**：每次找一个 `pivot`，分完左右以后，**只去可能有答案的那一边**

这句话很重要。

一定记住：

- **快排是两边都管**
- **Quick Select 是只管一边**

为什么只管一边？

因为我们不是想把全体排好。
我们只是想找到某一个排名的位置。

最常见的题就是：

- 找第 `k` 小
- 找第 `k` 大
- 找最小的 `k` 个数

比如找第 `2` 大。

排完序以后可能是：

`[1, 2, 3, 4, 5, 6, 7, 8]`

第 `2` 大就是 `7`。

但你会发现：

其实没必要为了拿到 `7`，把 `1, 2, 3, 4, 5, 6, 8` 全都认真排好。

Quick Select 就是利用这个想法省事。

---

## 第二部分：先讲核心思想，不上代码

这一部分先不急着看代码。

先把脑子里的画面建立起来。

### 1. pivot 到底是什么

`pivot` 就是你这一轮拿出来当“参照物”的那个数。

你可以理解成：

“先拿一个数出来，比它小的站左边，比它大的站右边，我看看它最后应该站哪。”

比如数组：

`[7, 2, 1, 6, 8, 5, 3, 4]`

我们先拿最后一个数 `4` 当 `pivot`。

这里：

- `pivot = 4`

### 2. partition 到底是什么

`partition` 就是“按 pivot 分家”。

说人话就是：

- 比 `pivot` 小的，扔左边
- 比 `pivot` 大的，扔右边
- 最后把 `pivot` 放到它该站的位置

注意。

这里不是“整个左边有序，整个右边有序”。

不是。

这里只是：

- 左边都比它小
- 右边都比它大或者大于等于它

左边内部乱一点没事。
右边内部乱一点也没事。

这点特别容易误会。

### 3. 为什么做完一次 partition，pivot 就知道自己位置了

这个点是 Quick Select 的灵魂。

还是看这个数组：

`[7, 2, 1, 6, 8, 5, 3, 4]`

拿 `4` 做 `pivot`。

如果一轮 partition 以后，数组变成：

`[2, 1, 3, 4, 8, 5, 7, 6]`

你看中间这个 `4`。

它左边是：

`[2, 1, 3]`

都比 `4` 小。

它右边是：

`[8, 5, 7, 6]`

都比 `4` 大。

那说明什么？

说明如果整个数组按从小到大排好，`4` 就一定会站在下标 `3` 这个位置。

因为它前面正好有 `3` 个数比它小。

所以：

- 下标 `0` 是第 `1` 小
- 下标 `1` 是第 `2` 小
- 下标 `2` 是第 `3` 小
- 下标 `3` 是第 `4` 小

所以这个 `4` 已经确定自己是第 `4` 小了。

这就是“pivot 知道自己最终位置了”的意思。

### 4. 为什么只去一边继续找

假设我们要找：

- 第 `3` 小

那目标下标就是：

- `2`

而刚才 `pivot = 4` 的位置是：

- `3`

因为 `3 > 2`，说明答案一定在左边。

为什么？

因为 `pivot` 已经是第 `4` 小了。

你要找第 `3` 小。
那只能在它左边。

反过来。

如果你要找第 `6` 小。

目标下标就是：

- `5`

这时 `pivot` 的位置 `3 < 5`。

那答案一定在右边。

所以我们根本不用两边都找。

**只去目标下标所在的那一边。**

这就是它比快排省事的地方。

### 5. 用一个具体小数组，慢慢手动走一轮

我们就用这个数组：

`[7, 2, 1, 6, 8, 5, 3, 4]`

目标：

- 找第 `5` 小

第 `5` 小对应的下标是：

- `4`

现在开始。

第一步，选 `pivot = 4`。

第二步，做 partition。

做完以后数组变成：

`[2, 1, 3, 4, 8, 5, 7, 6]`

此时：

- `pivot = 4`
- `pivot` 的下标是 `3`

我们要找的目标下标是 `4`。

比较一下：

- `pivotIndex = 3`
- `target = 4`

因为 `3 < 4`。

所以答案不可能在左边。

左边那一坨：

`[2, 1, 3]`

都比 `4` 小。

它们只可能是第 `1` 小、第 `2` 小、第 `3` 小。

而 `4` 自己是第 `4` 小。

那第 `5` 小只能去右边找。

右边这一段是：

`[8, 5, 7, 6]`

所以我们下一轮只看右边。

注意这个感觉：

Quick Select 每一轮不是“越来越有序”。

而是“越来越缩小搜索范围”。

这个理解很关键。

---

## 第三部分：最经典、最适合面试背诵的 C++ 写法

下面先给最经典的版本。

目标：

- 找第 `k` 大
- 使用 `vector<int>& nums`
- 使用最常见、最容易理解的 `partition`
- 先给递归版

### 完整代码

```cpp
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        int n = nums.size();
        int target = n - k;
        return quickSelect(nums, 0, n - 1, target);
    }

private:
    int quickSelect(vector<int>& nums, int l, int r, int target) {
        if (l == r) {
            return nums[l];
        }

        int pivotIndex = partition(nums, l, r);

        if (pivotIndex == target) {
            return nums[pivotIndex];
        }

        if (pivotIndex < target) {
            return quickSelect(nums, pivotIndex + 1, r, target);
        }

        return quickSelect(nums, l, pivotIndex - 1, target);
    }

    int partition(vector<int>& nums, int l, int r) {
        int pivot = nums[r];
        int i = l;

        for (int j = l; j < r; ++j) {
            if (nums[j] < pivot) {
                swap(nums[i], nums[j]);
                ++i;
            }
        }

        swap(nums[i], nums[r]);
        return i;
    }
};
```

### 先讲最容易晕的点：为什么第 k 大要转成 `n - k`

这段代码其实是在找：

**如果数组按从小到大排好，目标数应该站在哪个下标。**

比如：

- `nums = [3, 2, 1, 5, 6, 4]`
- `n = 6`
- 找第 `2` 大

排好以后是：

`[1, 2, 3, 4, 5, 6]`

第 `2` 大是 `5`。

它的下标是：

- `4`

怎么算出来？

- `n - k = 6 - 2 = 4`

所以：

- 找第 `1` 小，对应下标 `0`
- 找第 `2` 小，对应下标 `1`
- 找第 `k` 小，对应下标 `k - 1`
- 找第 `1` 大，对应下标 `n - 1`
- 找第 `2` 大，对应下标 `n - 2`
- 找第 `k` 大，对应下标 `n - k`

这个地方特别容易写错。

因为：

- 第 `k` 小看的是 `k - 1`
- 第 `k` 大看的是 `n - k`

别混。

### 逐段拆代码

```cpp
int findKthLargest(vector<int>& nums, int k) {
    int n = nums.size();
    int target = n - k;
    return quickSelect(nums, 0, n - 1, target);
}
```

这里干了三件事：

1. `n` 是数组长度。
2. `target` 是目标下标，不是目标值。
3. 我们要在整个区间 `[0, n - 1]` 里找这个下标。

这里再强调一次：

- `k` 说的是“第几个”，它是人类视角，通常从 `1` 开始
- `target` 说的是“数组下标”，它是代码视角，从 `0` 开始

这两个不是一回事。

---

```cpp
int quickSelect(vector<int>& nums, int l, int r, int target) {
    if (l == r) {
        return nums[l];
    }
```

这里的变量含义一定要记死：

- `l`：当前搜索区间左边界
- `r`：当前搜索区间右边界
- `target`：我们想找的最终下标

`if (l == r)` 的意思是：

当前区间只剩一个数了。

那还选什么。
答案就是它。

---

```cpp
int pivotIndex = partition(nums, l, r);
```

这一句的意思是：

在 `[l, r]` 这段里做一次 partition。

做完以后：

- `pivot` 被放到一个确定的位置
- 这个位置就是 `pivotIndex`

注意。

`partition` 返回的不是 `pivot` 的值。

返回的是：

**pivot 最后落下来的那个下标。**

这个点经常有人脑子一滑。

---

```cpp
if (pivotIndex == target) {
    return nums[pivotIndex];
}
```

为什么这里能直接返回？

因为 `pivotIndex == target` 的意思是：

这个 `pivot` 已经正好站到了我们要找的那个排名位置上。

比如：

- 我们要找下标 `4`
- 这轮 partition 后 `pivot` 正好落在下标 `4`

那它就是答案。

不需要继续找。

---

```cpp
if (pivotIndex < target) {
    return quickSelect(nums, pivotIndex + 1, r, target);
}
```

为什么 `pivotIndex < target` 时去右边？

因为 `pivot` 现在站得太靠左了。

比如：

- 目标下标是 `6`
- `pivot` 现在在下标 `3`

那说明：

- 下标 `0 ~ 3` 这些位置都已经不可能是答案

尤其是 `pivot` 自己也不可能再动了。

所以新的搜索区间只能是：

- `[pivotIndex + 1, r]`

这里的 `+1` 千万别漏。

因为 `pivotIndex` 这个位置已经判断完了。

再把它带进去，就很容易死循环。

---

```cpp
return quickSelect(nums, l, pivotIndex - 1, target);
```

为什么 `pivotIndex > target` 时去左边？

因为 `pivot` 站得太靠右了。

比如：

- 目标下标是 `2`
- `pivot` 现在在下标 `5`

那答案只能在左边。

新的区间就是：

- `[l, pivotIndex - 1]`

这里的 `-1` 也别漏。

因为 `pivot` 自己已经站稳了。

### 这一版代码的核心，你只要记住 4 句话

1. 先把“第 k 大”转成“升序后第几个下标”，也就是 `n - k`。
2. 每做一次 `partition`，就会得到一个 `pivotIndex`。
3. 如果 `pivotIndex == target`，直接返回。
4. 如果偏左就去右边，如果偏右就去左边。

---

## 第四部分：把 partition 单独掰开揉碎讲透

这一部分是最重要的。

很多人 Quick Select 学不会，不是不会 Quick Select。

而是 `partition` 没看懂。

我们把它单独拎出来。

```cpp
int partition(vector<int>& nums, int l, int r) {
    int pivot = nums[r];
    int i = l;

    for (int j = l; j < r; ++j) {
        if (nums[j] < pivot) {
            swap(nums[i], nums[j]);
            ++i;
        }
    }

    swap(nums[i], nums[r]);
    return i;
}
```

### 1. 为什么 pivot 常取 `nums[r]`

因为好写。

真的就是这个原因。

把最后一个数先当 `pivot`，会让代码非常顺。

因为：

- `j` 只需要扫 `l` 到 `r - 1`
- `pivot` 先老老实实待在末尾，不参与比较
- 扫完以后，再把 `pivot` 交换到中间去

对初学者来说，这版最容易写对。

不是说它永远最好。

而是说：

**它最适合先学懂。**

### 2. `i` 和 `j` 分别在干什么

这个点一定要慢慢看。

- `j`：一路往右扫，负责“检查当前这个数”
- `i`：指向“下一个应该放小于 pivot 的位置”

你可以把它想成：

- `j` 是巡逻的
- `i` 是摆放位置的

当 `j` 发现一个数比 `pivot` 小：

- 就把它交换到 `i` 那里
- 然后 `i` 往右走一步

所以在任意时刻，都可以这样理解：

- `nums[l ... i - 1]`：已经处理好，都是 `< pivot`
- `nums[i ... j - 1]`：已经看过了，但都 `>= pivot`
- `nums[j ... r - 1]`：还没看
- `nums[r]`：`pivot`

这个画面非常重要。

### 3. 为什么 `if (nums[j] < pivot)` 就交换

因为我们就是要把“小的数”不断塞到左边去。

如果 `nums[j] < pivot`：

- 说明它属于左边
- 但它现在不一定在左边正确区域里
- 所以把它和 `nums[i]` 交换

交换完以后：

- 这个小数就被放进左边区域了
- `i` 右移
- 左边区域扩大一格

如果 `nums[j] >= pivot`：

- 它就先留在原地
- `j` 继续往后扫

### 4. 为什么最后还要 `swap(nums[i], nums[r])`

因为前面扫描的时候，`pivot` 一直放在最右边没动。

扫完以后：

- `i` 正好停在“第一个应该放 pivot 的位置”

为什么？

因为：

- `i` 左边都已经是 `< pivot`
- `i` 到 `r - 1` 之间都是 `>= pivot`

那 `pivot` 最该放的位置，就是 `i`。

所以最后一步：

```cpp
swap(nums[i], nums[r]);
```

意思就是把 `pivot` 放到它该站的位置。

### 5. 用一个数组，一轮一轮走完整个 partition

我们还是用这个数组：

`[7, 2, 1, 6, 8, 5, 3, 4]`

设：

- `l = 0`
- `r = 7`
- `pivot = nums[r] = 4`
- `i = l = 0`

初始状态：

`[7, 2, 1, 6, 8, 5, 3, 4]`

下面 `j` 从 `0` 走到 `6`。

| j | nums[j] | 和 pivot=4 比 | 动作 | i 变化后 | 数组 |
|---|---|---|---|---|---|
| 0 | 7 | 7 < 4 吗？否 | 不动 | 0 | `[7, 2, 1, 6, 8, 5, 3, 4]` |
| 1 | 2 | 2 < 4 吗？是 | 交换 `nums[0]` 和 `nums[1]` | 1 | `[2, 7, 1, 6, 8, 5, 3, 4]` |
| 2 | 1 | 1 < 4 吗？是 | 交换 `nums[1]` 和 `nums[2]` | 2 | `[2, 1, 7, 6, 8, 5, 3, 4]` |
| 3 | 6 | 6 < 4 吗？否 | 不动 | 2 | `[2, 1, 7, 6, 8, 5, 3, 4]` |
| 4 | 8 | 8 < 4 吗？否 | 不动 | 2 | `[2, 1, 7, 6, 8, 5, 3, 4]` |
| 5 | 5 | 5 < 4 吗？否 | 不动 | 2 | `[2, 1, 7, 6, 8, 5, 3, 4]` |
| 6 | 3 | 3 < 4 吗？是 | 交换 `nums[2]` 和 `nums[6]` | 3 | `[2, 1, 3, 6, 8, 5, 7, 4]` |

扫描结束后：

- `i = 3`
- 说明下标 `3` 是 `pivot` 该去的地方

这时做最后一步：

```cpp
swap(nums[i], nums[r]);
```

也就是：

交换 `nums[3]` 和 `nums[7]`

数组变成：

`[2, 1, 3, 4, 8, 5, 7, 6]`

最后返回：

```cpp
return 3;
```

也就是返回 `pivotIndex = 3`。

### 6. partition 结束后，数组到底变成什么样

这版 `partition` 结束后，一定满足：

- `nums[l ... pivotIndex - 1] < pivot`
- `nums[pivotIndex] == pivot`
- `nums[pivotIndex + 1 ... r] >= pivot`

注意这里是：

- 左边严格小于
- 右边大于等于

为什么右边是“大于等于”？

因为代码里写的是：

```cpp
if (nums[j] < pivot)
```

只有严格小于才往左放。

等于 `pivot` 的，会留在右边那一坨。

这没问题。

Quick Select 一样能正常工作。

### 7. 最后一句话总结 partition 干了什么

`partition` 做的事就是：

**拿一个 pivot，当场把数组分成“比它小的一边”和“比它大或等于的一边”，再把 pivot 放到中间正确位置。**

这句话你要能自己说出来。

---

## 第五部分：最常见错误总结

这一部分建议你多看两遍。

很多人不是不会写。
而是老错在这些地方。

### 1. 第 k 大 / 第 k 小转换错误

这个是头号高频错误。

记住：

- 第 `k` 小，对应下标 `k - 1`
- 第 `k` 大，对应下标 `n - k`

例子：

- `n = 6`
- 第 `2` 小，下标是 `1`
- 第 `2` 大，下标是 `4`

别把“从左数”和“从右数”混了。

### 2. `n - k` 和 `k - 1` 搞混

这其实是上一条的具体翻车版。

很多人写找第 `k` 大时，手一抖写成：

```cpp
int target = k - 1;
```

这就错了。

因为 `k - 1` 是“第 `k` 小”的下标。

如果题目要的是第 `k` 大，你却写了 `k - 1`，整个方向都反了。

### 3. `target` 下标想错

`target` 不是值。

`target` 是：

**如果数组升序排好，答案应该站在哪个下标。**

比如：

- `nums = [9, 1, 6, 3, 8]`
- 找第 `2` 大

升序以后是：

`[1, 3, 6, 8, 9]`

答案是 `8`。

它的值是 `8`。

它的下标是 `3`。

代码里追的是下标 `3`，不是值 `8`。

### 4. `partition` 返回值含义没搞清

`partition` 返回的是：

- `pivot` 最后的下标

不是：

- 左边元素个数
- `pivot` 的值
- 下一轮起点

如果你把这个理解错，后面所有比较都会乱。

正确写法是拿它和 `target` 比：

```cpp
if (pivotIndex == target)
if (pivotIndex < target)
if (pivotIndex > target)
```

### 5. `l`、`r` 更新时漏掉 `+1` / `-1`

这是死循环重灾区。

比如：

```cpp
l = pivotIndex;
```

这就很危险。

因为 `pivotIndex` 这个位置已经确定了。

你下一轮还把它放进搜索区间里，就可能一直卡着不动。

正确是：

- 去右边：`l = pivotIndex + 1`
- 去左边：`r = pivotIndex - 1`

一定要让区间真正缩小。

### 6. 把 Quick Select 当成整个数组排好序

这也是很常见的误会。

Quick Select 找到答案后：

- 目标位置是对的
- 左边和右边只满足“相对 pivot 的大小关系”
- 但整个数组通常**不是完全有序**

比如某一轮后数组可能是：

`[2, 1, 3, 4, 8, 5, 7, 6]`

你看右边：

`[8, 5, 7, 6]`

明显没排好。

所以别以为跑完 Quick Select，整个数组就自动有序了。

不会。

### 7. 边界写成死循环

比如你写迭代版：

```cpp
while (l <= r)
```

这个条件本身没问题。

问题通常出在：

- 你更新边界没缩小
- 或者 `partition` 的区间风格和你的 `while` 风格不统一

最常见死循环原因就是：

- `l = pivotIndex`
- `r = pivotIndex`

这种写法看起来只差一点。

实际上是大坑。

### 8. 重复元素时脑子乱

比如数组：

`[3, 2, 3, 1, 2, 4, 5, 5, 6]`

找第 `4` 大。

这里有重复的 `3`、`2`、`5`。

很多人这时候就开始慌：

- “相等的到底算左边还是右边？”
- “pivot 最终位置还准吗？”

先别慌。

对我们这版代码来说：

- `< pivot` 的放左边
- `>= pivot` 的留右边

所以等于 `pivot` 的元素会待在右边区域。

这不影响 Quick Select。

因为我们本来就不是在追某个唯一值。

我们追的是某个排名下标。

有重复值时，一个值可能对应多个合法位置。

但 Quick Select 还是能正确找到目标下标上的那个值。

### 9. `[l, r]` 和 `[l, r)` 区间风格混乱

这是代码明明很短，却总写错的根源之一。

你这篇教程里看到的版本，统一使用：

**闭区间 `[l, r]`**

也就是：

- `l` 和 `r` 都是有效下标
- `partition(nums, l, r)` 会处理到 `r`
- base case 是 `l == r`
- 去右边是 `pivotIndex + 1`
- 去左边是 `pivotIndex - 1`

如果你脑子里一半用 `[l, r]`，一半用 `[l, r)`：

- 循环条件会错
- `j < r` 还是 `j <= r` 会错
- 递归边界会错
- 返回值含义也容易跟着乱

所以初学阶段最稳的做法就是：

**从头到尾只用一种区间风格。**

---

## 第六部分：再讲一版迭代写法

递归版讲懂以后，再看迭代版就很自然了。

很多面试里，迭代版反而更稳。

原因很简单：

- 不容易漏递归返回
- 不容易栈太深
- 代码控制感更强

### 迭代版完整代码

```cpp
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        int n = nums.size();
        int target = n - k;
        int l = 0;
        int r = n - 1;

        while (l <= r) {
            int pivotIndex = partition(nums, l, r);

            if (pivotIndex == target) {
                return nums[pivotIndex];
            }

            if (pivotIndex < target) {
                l = pivotIndex + 1;
            } else {
                r = pivotIndex - 1;
            }
        }

        return -1;
    }

private:
    int partition(vector<int>& nums, int l, int r) {
        int pivot = nums[r];
        int i = l;

        for (int j = l; j < r; ++j) {
            if (nums[j] < pivot) {
                swap(nums[i], nums[j]);
                ++i;
            }
        }

        swap(nums[i], nums[r]);
        return i;
    }
};
```

### 迭代版和递归版到底差在哪

递归版的想法是：

- “我判断完后，直接递归去那一边继续找”

迭代版的想法是：

- “我不递归，我自己改 `l` 和 `r`，然后继续 `while`”

本质是一回事。

只是写法不同。

### 对比一下

递归版：

- 更像题解思路
- 比较直观
- 容易理解“去左边还是去右边”

迭代版：

- 面试里经常更稳
- 少了递归调用
- 不用担心递归栈

### 空间复杂度区别

递归版：

- 额外空间来自递归栈
- 平均大约是 `O(log n)`
- 最坏可能到 `O(n)`

迭代版：

- 额外空间基本就是几个变量
- 是 `O(1)`

所以如果面试官追问：

“能不能不用递归？”

你就直接写迭代版。

---

## 第七部分：常见变形

这一部分讲最常用的几个。

不讲太花。

### 1. 找第 k 小

这个最简单。

如果要找第 `k` 小：

```cpp
int target = k - 1;
```

因为升序排好后：

- 第 `1` 小在下标 `0`
- 第 `2` 小在下标 `1`
- 第 `k` 小在下标 `k - 1`

剩下代码几乎不变。

### 2. 找第 k 大

如果要找第 `k` 大：

```cpp
int target = n - k;
```

因为升序排好后：

- 第 `1` 大在最后
- 第 `2` 大在倒数第二
- 第 `k` 大在下标 `n - k`

这就是为什么很多题明明写的是“第 k 大”，代码里却总是在做“升序下标转换”。

### 3. 找最小的 k 个数

这个题也很常见。

思路是：

1. 让 Quick Select 找到下标 `k - 1`
2. 这样数组前 `k` 个位置就会放着最小的 `k` 个数
3. 但这 `k` 个数内部不一定有序

比如：

```cpp
vector<int> getLeastNumbers(vector<int>& nums, int k) {
    if (k == 0) {
        return {};
    }

    int l = 0;
    int r = nums.size() - 1;
    int target = k - 1;

    while (l <= r) {
        int pivotIndex = partition(nums, l, r);

        if (pivotIndex == target) {
            break;
        }

        if (pivotIndex < target) {
            l = pivotIndex + 1;
        } else {
            r = pivotIndex - 1;
        }
    }

    return vector<int>(nums.begin(), nums.begin() + k);
}
```

这里要注意：

返回的前 `k` 个数，通常只是“这 `k` 个数是最小的 `k` 个”。

不保证它们内部有序。

如果题目要求这 `k` 个数也升序，那你再对这 `k` 个数排一下。

### 4. 为什么 Quick Select 平均是 `O(n)`，最坏是 `O(n^2)`

这个面试很喜欢问。

先说平均为什么是 `O(n)`。

因为每一轮我们只会进一边。

不是像快排那样两边都递归。

如果每次 `pivot` 分得还行，规模大概会像这样缩：

- 第一轮处理 `n`
- 第二轮处理 `n / 2`
- 第三轮处理 `n / 4`
- 第四轮处理 `n / 8`

加起来像这样：

`n + n / 2 + n / 4 + ...`

这个和是 `2n` 级别。

所以平均是 `O(n)`。

再说最坏为什么是 `O(n^2)`。

如果你每次都选到特别烂的 `pivot`。

比如每次都正好选到当前区间最大值或最小值。

那规模会变成：

- 第一轮处理 `n`
- 第二轮处理 `n - 1`
- 第三轮处理 `n - 2`

一路加下去就是：

`n + (n - 1) + (n - 2) + ...`

这就是 `O(n^2)`。

### 5. 为什么随机选 pivot 可以降低退化风险

如果你总是固定选 `nums[r]` 当 `pivot`。

那某些特别倒霉的输入下，就容易一直选到很差的位置。

比如数组本来就接近有序。

这时退化风险会更高。

解决办法很简单：

每轮先随机选一个下标，把它和 `nums[r]` 交换。

然后再照常做 partition。

像这样：

```cpp
int randomIndex = l + rand() % (r - l + 1);
swap(nums[randomIndex], nums[r]);
int pivotIndex = partition(nums, l, r);
```

这样做的好处是：

不会老是死盯着某个固定位置选 `pivot`。

平均表现会更稳。

面试里你可以这样说：

“最坏还是 `O(n^2)`，但随机化以后，退化情况更不容易撞上，期望时间更稳。”

这就够了。

---

## 第八部分：面试怎么说

下面给你两版口语回答。

### 30 秒版本

如果面试官问：

“Quick Select 你讲一下。”

你可以这么说：

> Quick Select 就是在快排的 partition 思想上，专门用来找第 k 大、第 k 小这种排名问题的。它每次选一个 pivot，把数组分成左右两边。分完以后，pivot 的位置就确定了。如果这个位置正好是目标下标，就直接返回；如果偏左，就去右边找；如果偏右，就去左边找。和快排最大的区别是，快排两边都排，Quick Select 只进一边，所以平均时间可以做到 O(n)。

### 2 分钟版本

如果面试官让你多展开一点，你可以这么说：

> 我一般把 Quick Select 理解成“只找答案，不把全数组排完”的快排变形。做法是每轮选一个 pivot，然后做 partition。以最常见的写法来说，我会拿 `nums[r]` 当 pivot，用一个指针 `j` 扫区间，用另一个指针 `i` 维护“小于 pivot 区域”的边界。扫描结束后，把 pivot 换到 `i` 的位置，这样 `pivotIndex` 左边都比它小，右边都大于等于它。  
>   
> 接下来就看 `pivotIndex` 和目标下标 `target` 的关系。如果相等，答案就是它；如果 `pivotIndex < target`，说明答案在右边；如果 `pivotIndex > target`，说明答案在左边。因为每轮只进一边，所以它和快排不一样，快排是两边都递归。  
>   
> 如果题目是找第 k 大，我会先把它转成升序数组里的下标 `n - k`；如果是找第 k 小，就是 `k - 1`。平均时间复杂度是 O(n)，最坏 O(n^2)。为了降低退化风险，可以随机选 pivot。

这两版你都值得练一下。

因为：

- 30 秒版适合先快速回答
- 2 分钟版适合面试官追问时继续展开

---

## 第九部分：最后给一份最值得背的模板

如果你只想背一份最稳、最好写、面试最不容易翻车的模板。

我推荐你背这一版：

- 迭代版
- 闭区间 `[l, r]`
- `pivot = nums[r]`
- Lomuto 风格 partition

### 推荐背诵模板

```cpp
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        int n = nums.size();
        int target = n - k;
        int l = 0;
        int r = n - 1;

        while (l <= r) {
            int pivotIndex = partition(nums, l, r);

            if (pivotIndex == target) {
                return nums[pivotIndex];
            }

            if (pivotIndex < target) {
                l = pivotIndex + 1;
            } else {
                r = pivotIndex - 1;
            }
        }

        return -1;
    }

private:
    int partition(vector<int>& nums, int l, int r) {
        int pivot = nums[r];
        int i = l;

        for (int j = l; j < r; ++j) {
            if (nums[j] < pivot) {
                swap(nums[i], nums[j]);
                ++i;
            }
        }

        swap(nums[i], nums[r]);
        return i;
    }
};
```

### 背诵重点提示

你就死记下面这几句：

1. 找第 `k` 大，先转成 `target = n - k`。
2. `partition` 返回的是 `pivot` 的最终下标。
3. `pivotIndex == target`，直接返回。
4. `pivotIndex < target`，去右边，所以 `l = pivotIndex + 1`。
5. `pivotIndex > target`，去左边，所以 `r = pivotIndex - 1`。
6. 整套代码统一使用闭区间 `[l, r]`，别中途切风格。

如果这六句你脑子里很稳。

Quick Select 基本就不会写崩。

---

## 最后再帮你收个尾

如果你现在还是觉得有点绕，先别急着背全部。

你先只做这三件事：

1. 把 `partition` 的那张表自己手推一遍。
2. 记住第 `k` 大是 `n - k`，第 `k` 小是 `k - 1`。
3. 记住 Quick Select 和快排最大的区别是：**快排两边都排，Quick Select 只找一边。**

这三件事一稳，后面代码就不再像天书。

还有 Hoare、三路划分这些进阶版本。

但初学者先把最经典这一版吃透。

先把这一版写顺。
再谈进阶。
