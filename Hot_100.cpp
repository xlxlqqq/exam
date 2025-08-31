#include<iostream>
#include<vector>
#include<algorithm>
#include<unordered_map>
#include<unordered_set>
#include<deque>
#include<stack>//栈
#include<queue>
//#include <sstream>
#include<string>
//#include<list>
#include<numeric>
using namespace std;

////*******************************************       哈希      ********************************************////
class Solution_Hash {
public:
	//哈希 - 两数之和 - 1
	/*
	给定一个整数数组 nums 和一个整数目标值 target，请你在该数组中找出 和为目标值 target  的那 两个 整数，并返回它们的数组下标。

	你可以假设每种输入只会对应一个答案，并且你不能使用两次相同的元素。

	你可以按任意顺序返回答案。

	示例 1：
	输入：nums = [2,7,11,15], target = 9
	输出：[0,1]
	解释：因为 nums[0] + nums[1] == 9 ，返回 [0, 1] 。

	示例 2：
	输入：nums = [3,2,4], target = 6
	输出：[1,2]

	示例 3：
	输入：nums = [3,3], target = 6
	输出：[0,1]
	*/
	vector<int> twoSum(vector<int>& nums, int target)
	{
		int n = nums.size();
		unordered_map<int, int> mp;
		for (int i = 0; i < n; i++)
		{
			auto it = mp.find(target - nums[i]);
			if (it != mp.end())
			{
				return { i,it->second };
			}
			mp[nums[i]] = i;
		}
		return{};
	}

	//哈希 - 字母异位词分组 - 49
	/*
	给你一个字符串数组，请你将 字母异位词 组合在一起。可以按任意顺序返回结果列表。

	字母异位词 是由重新排列源单词的所有字母得到的一个新单词。

	示例 1:
	输入: strs = ["eat", "tea", "tan", "ate", "nat", "bat"]
	输出: [["bat"],["nat","tan"],["ate","eat","tea"]]

	示例 2:
	输入: strs = [""]
	输出: [[""]]

	示例 3:
	输入: strs = ["a"]
	输出: [["a"]]
	*/
	vector<vector<string>> groupAnagrams(vector<string>& strs) 
	{
		vector<vector<string>> ans;
		unordered_map<string, vector<string>> mp;//键:排序好的字符串，值是一个包含了所有字母异位词的 vector<string>
		//遍历字符串数组 strs
		for (string& str : strs)//将数组 strs 中的每个字符串依次赋值给 str 变量，并进行处理。
		{
			string cur = str;//备份
			sort(str.begin(), str.end());//例如：tea -> aet
			mp[str].emplace_back(cur);//制作 哈希表
		}
		//将哈希表转换为答案形式
		for (auto it = mp.begin(); it != mp.end(); ++it)
		{
			ans.emplace_back(it->second);
		}
		return ans;
	}

	//哈希 - 最长连续序列 - 128
	/*
	给定一个未排序的整数数组 nums ，找出数字连续的最长序列（不要求序列元素在原数组中连续）的长度。

	请你设计并实现时间复杂度为 O(n) 的算法解决此问题。

	示例 1：
	输入：nums = [100,4,200,1,3,2]
	输出：4
	解释：最长数字连续序列是 [1, 2, 3, 4]。它的长度为 4。
	
	示例 2：
	输入：nums = [0,3,7,2,5,8,4,6,0,1]
	输出：9
	*/
	int longestConsecutive(vector<int>& nums) 
	{
		//储存唯一元素，移除重复元素
		unordered_set<int> st;
		int ans = 0;
		for (const int& num : nums)
		{
			st.insert(num);
		}

		//遍历哈希集合
		for (const int& num : st)
		{
			//判断 num - 1 是否在集合中。如果不在，意味着num是一个新起点
			if (!st.count(num - 1))
			{
				int curNum = num;
				int curLength = 1;
				curNum += 1;
				while (st.count(curNum))
				{
					curNum++;
					curLength++;
				}

				ans = max(ans, curLength);
			}
		}
		return ans;
	}
};

////*******************************************      双指针     ********************************************////
class Solution_Dual_pointers 
{
public:


	//双指针 - 移动零 - 283
	/*
	给定一个数组 nums，编写一个函数将所有 0 移动到数组的末尾，同时保持非零元素的相对顺序。
	请注意 ，必须在不复制数组的情况下原地对数组进行操作。
	示例 1:
	输入: nums = [0,1,0,3,12]
	输出: [1,3,12,0,0]

	示例 2:
	输入: nums = [0]
	输出: [0]
	*/
	void moveZeroes(vector<int>& nums)
	{
		int n = nums.size();
		int left = 0;//左指针
		int right = 0;//右指针
		while (right < n)
		{
			if (nums[right])//右指针非0
			{
				swap(nums[left], nums[right]);
				left++;
			}
			right++;
		}
	}

	//双指针 - 盛最多水的容器 - 11
	/*
	给定一个长度为 n 的整数数组 height 。有 n 条垂线，第 i 条线的两个端点是 (i, 0) 和 (i, height[i]) 。

	找出其中的两条线，使得它们与 x 轴共同构成的容器可以容纳最多的水。

	返回容器可以储存的最大水量。

	说明：你不能倾斜容器。
	示例 1：
	输入：[1,8,6,2,5,4,8,3,7]
	输出：49
	解释：图中垂直线代表输入数组 [1,8,6,2,5,4,8,3,7]。在此情况下，容器能够容纳水（表示为蓝色部分）的最大值为 49。

	示例 2：
	输入：height = [1,1]
	输出：1
	*/
	int maxArea(vector<int>& height)
	{
		int n = height.size();
		int ans = 0;
		int left = 0;
		int right = n - 1;
		while (left < right)
		{
			if (height[left] <= height[right])
			{
				int cur = height[left] * (right - left);
				ans = max(ans, cur);
				left++;
			}
			else
			{
				int cur = height[right] * (right - left);
				ans = max(ans, cur);
				right--;
			}
		}
		return ans;
	}
	


	//双指针 - 三数之和 - 15
	/*
	给你一个整数数组 nums ，判断是否存在三元组 [nums[i], nums[j], nums[k]] 满足 i != j、i != k 且 j != k ，同时还满足 nums[i] + nums[j] + nums[k] == 0 。请你返回所有和为 0 且不重复的三元组。

	注意：答案中不可以包含重复的三元组。

	示例 1：
	输入：nums = [-1,0,1,2,-1,-4]
	输出：[[-1,-1,2],[-1,0,1]]
	解释：
	nums[0] + nums[1] + nums[2] = (-1) + 0 + 1 = 0 。
	nums[1] + nums[2] + nums[4] = 0 + 1 + (-1) = 0 。
	nums[0] + nums[3] + nums[4] = (-1) + 2 + (-1) = 0 。
	不同的三元组是 [-1,0,1] 和 [-1,-1,2] 。
	注意，输出的顺序和三元组的顺序并不重要。

	示例 2：
	输入：nums = [0,1,1]
	输出：[]
	解释：唯一可能的三元组和不为 0 。

	示例 3：
	输入：nums = [0,0,0]
	输出：[[0,0,0]]
	解释：唯一可能的三元组和为 0 。
	*/
	vector<vector<int>> threeSum(vector<int>& nums)
	{
		int n = nums.size();
		sort(nums.begin(), nums.end());//排序
		vector<vector<int>> ans;

		//遍历a
		for (int first = 0; first < n - 2; ++first)
		{
			if (nums[first] > 0)
			{
				break;
			}
			//避免重复a
			if (first > 0 && nums[first] == nums[first - 1])
			{
				continue;
			}

			//初始化指针
			int third = n - 1;
			int target = -nums[first]; //利用双指针查询b,c，b+c = -a

			//遍历b
			for (int second = first + 1; second < n; ++second)
			{
				//避免重复b
				if (second > first + 1 && nums[second] == nums[second - 1])
				{
					continue;
				}
				//移动c的指针
				while (second<third && nums[second] + nums[third] > target)
				{
					--third;
				}
				if (second == third)
				{
					break;
				}
				//找到
				if (nums[second] + nums[third] == target)
				{
					ans.push_back({ nums[first],nums[second] , nums[third] });
				}
			}
		}
		return ans;
	}

	//双指针 - 接雨水 - 42
	/*
	给定 n 个非负整数表示每个宽度为 1 的柱子的高度图，计算按此排列的柱子，下雨之后能接多少雨水。

	示例 1：
	输入：height = [0,1,0,2,1,0,1,3,2,1,2,1]
	输出：6
	解释：上面是由数组 [0,1,0,2,1,0,1,3,2,1,2,1] 表示的高度图，在这种情况下，可以接 6 个单位的雨水（蓝色部分表示雨水）。

	示例 2：
	输入：height = [4,2,0,3,2,5]
	输出：9
	*/
	int trap(vector<int>& height)
	{
		int ans = 0;//雨水量累计
		int left = 0;
		int right = height.size() - 1;
		int leftMax = 0;
		int rightMax = 0;

		while (left < right)
		{
			//更新最大高度
			leftMax = max(leftMax, height[left]);
			rightMax = max(rightMax, height[right]);

			//如果左侧高度小于右侧高度
			if (height[left] < height[right])
			{
				ans += leftMax - height[left];
				++left;
			}
			else
			{
				ans += rightMax - height[right];
				--right;
			}

		}
		return ans;

	}

};


////*******************************************     滑动窗口     ********************************************////
class Solution_Slide_Window 
{
public:
	
	//滑动窗口 - 无重复字符的最长子串 - 3
	/*
	给定一个字符串 s ，请你找出其中不含有重复字符的 最长
	子串的长度。

	示例 1:
	输入: s = "abcabcbb"
	输出: 3
	解释: 因为无重复字符的最长子串是 "abc"，所以其长度为 3。

	示例 2:
	输入: s = "bbbbb"
	输出: 1
	解释: 因为无重复字符的最长子串是 "b"，所以其长度为 1。

	示例 3:
	输入: s = "pwwkew"
	输出: 3
	解释: 因为无重复字符的最长子串是 "wke"，所以其长度为 3。
	请注意，你的答案必须是 子串 的长度，"pwke" 是一个子序列，不是子串。
	*/
	int lengthOfLongestSubstring(string s)
	{
		unordered_set<char> st;
		int n = s.size();
		int ans = 0;

		int right = 0;// 左指针向右移动一格，移除一个字符
		for (int left = 0; left < n; left++)
		{
			//移动左指针
			if (left != 0)
			{
				st.erase(s[left - 1]);
			}

			while (right < n && !st.count(s[right]))
			{
				st.insert(s[right]);
				++right;
			}
			ans = max(ans, right - left);
		}
		return ans;
	}

	//滑动窗口 - 找到字符串中所有字母异位词 - 438
	/*
	给定两个字符串 s 和 p，找到 s 中所有 p 的
	异位词的子串，返回这些子串的起始索引。不考虑答案输出的顺序。

	示例 1:
	输入: s = "cbaebabacd", p = "abc"
	输出: [0,6]
	解释:
	起始索引等于 0 的子串是 "cba", 它是 "abc" 的异位词。
	起始索引等于 6 的子串是 "bac", 它是 "abc" 的异位词。

	示例 2:
	输入: s = "abab", p = "ab"
	输出: [0,1,2]
	解释:
	起始索引等于 0 的子串是 "ab", 它是 "ab" 的异位词。
	起始索引等于 1 的子串是 "ba", 它是 "ab" 的异位词。
	起始索引等于 2 的子串是 "ab", 它是 "ab" 的异位词。
	*/
	vector<int> findAnagrams(string s, string p)
	{
		vector<int> ans;
		int m = s.size();
		int n = p.size();
		if (m < n) return {};

		vector<int> sCount(26);//存储字符串 s 的字符计数
		vector<int> pCount(26);//存储字符串 p 的字符计数

		//将字符串关系映射到数组
		for (int i = 0; i < n; ++i)
		{
			++sCount[s[i] - 'a'];//'a' - 'a' = 0（索引 0） 、 'b' - 'a' = 1（索引 1）......索引位置数值为1
			++pCount[p[i] - 'a'];
		}

		// 如果初始窗口的计数与 p 的计数相同，则记录下索引 0
		if (sCount == pCount)
		{
			ans.emplace_back(0);
		}

		//滑动窗口
		for (int left = 0; left < m - n; ++left)
		{
			// 移动窗口：移除 s 的左边字符，添加右边新字符
			--sCount[s[left] - 'a'];
			++sCount[s[left + n] - 'a'];

			if (sCount == pCount)
			{
				ans.emplace_back(left + 1);
			}
		}
		return ans;
	}
	/*
	示例
	假设我们有 nums = [1, 1, 1] 和 k = 2：

	初始化：

	count = 0, pre = 0
	mp = {0: 1}
	遍历数组：

	i = 0:
	pre += 1 -> pre = 1
	mp = {0: 1, 1: 1}
	i = 1:
	pre += 1 -> pre = 2
	mp.containsKey(2 - 2) (即 mp.containsKey(0)) -> true
	count += mp.get(0) -> count = 1
	mp.put(2, 1) -> mp = {0: 1, 1: 1, 2: 1}
	i = 2:
	pre += 1 -> pre = 3
	mp.containsKey(3 - 2) (即 mp.containsKey(1)) -> true
	count += mp.get(1) -> count = 2
	mp.put(3, 1) -> mp = {0: 1, 1: 1, 2: 1, 3: 1}
	结束：

	返回 count = 2，表示有两个和为 2 的子数组（[1, 1] 和 [1, 1]）。
	*/



};


////*******************************************      子串     ********************************************////
class Solution_Substrings
{
public:

//子串 - 和为K的子数组 - 560
/*
给你一个整数数组 nums 和一个整数 k ，请你统计并返回 该数组中和为 k 的子数组的个数 。
子数组是数组中元素的连续非空序列。

示例 1：
输入：nums = [1,1,1], k = 2
输出：2

示例 2：
输入：nums = [1,2,3], k = 3
输出：2
*/
	int subarraySum(vector<int>& nums, int k)
	{
		unordered_map<int, int> mp;// 哈希表，用于存储前缀和及其出现次数
		mp[0] = 1;// 初始化前缀和为 0 的情况，出现次数为 1。这是因为如果前缀和直接等于 k，就可以算作一个有效的子数组。
		int ans = 0;//用于记录和为K的子数组数量
		int preSum = 0;//前缀和

		for (auto& x : nums)
		{
			preSum += x;
			if (mp.find(preSum - k) != mp.end())// 检查是否存在前缀和为 pre - k
			{
				ans += mp[preSum - k];
			}
			mp[preSum]++;//哈希表：key为nums成员数字，val++
		}
		return ans;
	}




	//子串 - 滑动窗口最大值 - 239
	/*
	给你一个整数数组 nums，有一个大小为 k 的滑动窗口从数组的最左侧移动到数组的最右侧。你只可以看到在滑动窗口内的 k 个数字。滑动窗口每次只向右移动一位。

	返回 滑动窗口中的最大值。

	示例 1：
	输入：nums = [1,3,-1,-3,5,3,6,7], k = 3
	输出：[3,3,5,5,6,7]
	解释：
	滑动窗口的位置                最大值
	---------------               -----
	[1  3  -1] -3  5  3  6  7       3
	 1 [3  -1  -3] 5  3  6  7       3
	 1  3 [-1  -3  5] 3  6  7       5
	 1  3  -1 [-3  5  3] 6  7       5
	 1  3  -1  -3 [5  3  6] 7       6
	 1  3  -1  -3  5 [3  6  7]      7

	示例 2：
	输入：nums = [1], k = 1
	输出：[1]
	*/
	vector<int> maxSlidingWindow(vector<int>& nums, int k)
	{
		int n = nums.size();
		deque<int> q;//双端队列，用于储存索引

		//遍历第一个窗口的元素
		for (int i = 0; i < k; ++i)
		{
			//如果队列不为空且当前元素大于或等于队列中最后一个索引对应的元素，则从队列中移除该索引
			//这样做的目的是保持队列中的索引对应的元素是单调递减的，即队列前面的索引对应的元素永远大于等于后面的索引对应的元素。
			while (!q.empty() && nums[i] >= nums[q.back()])
			{
				q.pop_back();//移除小于当前元素的索引
			}
			q.push_back(i);//将当前元素的索引加入队列
		}

		vector<int> ans = { nums[q.front()] };

		//处理剩余窗口
		for (int i = k; i < n; ++i)
		{
			while (!q.empty() && nums[i] >= nums[q.back()])
			{
				q.pop_back();// 移除小于当前元素的索引

			}
			q.push_back(i);// 将当前元素的索引加入队列

			if (q.front() <= i - k)
			{
				q.pop_front();// 移除超出窗口范围的索引
			}
			ans.push_back(nums[q.front()]);
		}
		return ans;
	}
	/*
	示例
	假设 nums = [1, 1, 1] 和 k = 2：

	初始化：

	mp = {0: 1}, count = 0, pre = 0
	遍历数组：

	i = 0 (x = 1):
	pre += 1 -> pre = 1
	mp.find(1 - 2): mp.find(-1) 不存在。
	mp[1]++ -> mp = {0: 1, 1: 1}
	i = 1 (x = 1):
	pre += 1 -> pre = 2
	mp.find(2 - 2): mp.find(0) 存在，count += mp[0] -> count = 1。
	mp[2]++ -> mp = {0: 1, 1: 1, 2: 1}
	i = 2 (x = 1):
	pre += 1 -> pre = 3
	mp.find(3 - 2): mp.find(1) 存在，count += mp[1] -> count = 2。
	mp[3]++ -> mp = {0: 1, 1: 1, 2: 1, 3: 1}
	结束：

	返回 count = 2，表示有两个和为 2 的子数组（[1, 1] 和 [1, 1]）。

	*/



	//子串 - 最小覆盖子串 - 76
	/*
	给你一个字符串 s 、一个字符串 t 。返回 s 中涵盖 t 所有字符的最小子串。如果 s 中不存在涵盖 t 所有字符的子串，则返回空字符串 "" 。

	注意：
	对于 t 中重复字符，我们寻找的子字符串中该字符数量必须不少于 t 中该字符数量。
	如果 s 中存在这样的子串，我们保证它是唯一的答案。

	示例 1：
	输入：s = "ADOBECODEBANC", t = "ABC"
	输出："BANC"
	解释：最小覆盖子串 "BANC" 包含来自字符串 t 的 'A'、'B' 和 'C'。

	示例 2：
	输入：s = "a", t = "a"
	输出："a"
	解释：整个字符串 s 是最小覆盖子串。

	示例 3:
	输入: s = "a", t = "aa"
	输出: ""
	解释: t 中两个字符 'a' 均应包含在 s 的子串中，
	因此没有符合条件的子字符串，返回空字符串。
	*/
	unordered_map<char, int> mp_t;//用于记录字符串 t 中每个字符的出现次数
	unordered_map<char, int> mp_now;//用于记录当前窗口中字符的出现次数

	//check()用于检查当前窗口是否包含 t 中所有字符的需求
	bool check()
	{
		for (auto it = mp_t.begin(); it != mp_t.end(); it++)
		{
			if (mp_now[it->first] < it->second)
			{
				return false;
			}
		}
		return true;
	}

	string minWindow(string s, string t)
	{
		for (const auto& c : t)
		{
			mp_t[c]++;// 统计 t 中每个字符的出现次数
		}

		//初始化双指针
		int left = 0;
		int right =0;
		//初始化最小窗口长度、起止位置
		int len = INT_MAX;
		int ansLeft = -1;
		int ansRight = -1;

		while (right<int(s.size()))
		{
			//在mp_t中找到
			if (mp_t.find(s[right]) != mp_t.end())
			{
				// 更新当前窗口mp_now中字符的计数
				mp_now[s[right]]++;
			}
			// 检查当前窗口是否包含 t 的所有字符
			while (check() && left <= right)
			{
				// 如果当前窗口更小，则更新
				if (right - left + 1 < len)
				{
					len = right - left + 1;
					ansLeft = left;
				}
				mp_now[s[left]]--;
				left++;
			}
			right++;
		}
		return ansLeft == -1 ? "" : s.substr(ansLeft, len);//substr ：从字符串 s 中提取一个子串。ansL 是子串的起始位置，len 是子串的长度。
	}
	/*
	假设 s = "ADOBECODEBANC" 和 t = "ABC"：

	初始化：
	ori 为 {'A': 1, 'B': 1, 'C': 1}，cnt 为空。
	处理字符串 s：

	移动 r 指针并增加 cnt 的计数：
	r = 0，字符 A：cnt = {'A': 1}
	r = 1，字符 D：cnt = {'A': 1, 'D': 1}
	r = 2，字符 O：cnt = {'A': 1, 'D': 1, 'O': 1}
	r = 3，字符 B：cnt = {'A': 1, 'D': 1, 'O': 1, 'B': 1}
	r = 4，字符 E：cnt = {'A': 1, 'D': 1, 'O': 1, 'B': 1, 'E': 1}
	r = 5，字符 C：cnt = {'A': 1, 'D': 1, 'O': 1, 'B': 1, 'E': 1, 'C': 1}，满足条件，进入收缩窗口。
	更新 len 和 ansL。
	移除 A：cnt = {'D': 1, 'B': 1, 'E': 1, 'C': 1}，继续收缩。
	移除 D，继续。
	移除 O，此时 cnt 中没有 A，停止收缩。
	继续移动 r，直到结束。
	最终结果：

	找到的最小窗口为 BANC，返回 BANC。
	*/
};


////*******************************************    普通数组     ********************************************////
class Solution_Arrays
{
public:
	//普通数组 - 最大子数组和 - 53
	/*
	给你一个整数数组 nums ，请你找出一个具有最大和的连续子数组（子数组最少包含一个元素），返回其最大和。
	子数组是数组中的一个连续部分。

	示例 1：
	输入：nums = [-2,1,-3,4,-1,2,1,-5,4]
	输出：6
	解释：连续子数组 [4,-1,2,1] 的和最大，为 6 。

	示例 2：
	输入：nums = [1]
	输出：1

	示例 3：
	输入：nums = [5,4,-1,7,8]
	输出：23
	*/
	int maxSubArray(vector<int>& nums) 
	{
		int preSum = 0;
		int ans = nums[0];
		for (const auto& num : nums)
		{
			preSum = max(preSum + num, num);
			ans = max(ans, preSum);
		}
		return ans;
	}
	/*
	示例
	假设 nums = [-2, 1, -3, 4, -1, 2, 1, -5, 4]：

	初始化：

	pre = 0, maxAns = -2（nums[0]）。
	遍历元素：

	x = -2：pre = max(0 - 2, -2) = -2；maxAns = max(-2, -2) = -2
	x = 1：pre = max(-2 + 1, 1) = 1；maxAns = max(-2, 1) = 1
	x = -3：pre = max(1 - 3, -3) = -2；maxAns = max(1, -2) = 1
	x = 4：pre = max(-2 + 4, 4) = 4；maxAns = max(1, 4) = 4
	x = -1：pre = max(4 - 1, -1) = 3；maxAns = max(4, 3) = 4
	x = 2：pre = max(3 + 2, 2) = 5；maxAns = max(4, 5) = 5
	x = 1：pre = max(5 + 1, 1) = 6；maxAns = max(5, 6) = 6
	x = -5：pre = max(6 - 5, -5) = 1；maxAns = max(6, 1) = 6
	x = 4：pre = max(1 + 4, 4) = 5；maxAns = max(6, 5) = 6
	最后返回 maxAns = 6，即最大连续子数组和为 6（子数组为 [4, -1, 2, 1]）。
		*/


	//普通数组 - 合并区间 - 56
	/*
	以数组 intervals 表示若干个区间的集合，其中单个区间为 intervals[i] = [starti, endi] 。请你合并所有重叠的区间，并返回 一个不重叠的区间数组，该数组需恰好覆盖输入中的所有区间 。

	示例 1：
	输入：intervals = [[1,3],[2,6],[8,10],[15,18]]
	输出：[[1,6],[8,10],[15,18]]
	解释：区间 [1,3] 和 [2,6] 重叠, 将它们合并为 [1,6].

	示例 2：
	输入：intervals = [[1,4],[4,5]]
	输出：[[1,5]]
	解释：区间 [1,4] 和 [4,5] 可被视为重叠区间。
	*/
	vector<vector<int>> merge(vector<vector<int>>& intervals) 
	{
		//if (intervals.size() == 0)
		//{
		//	return {};
		//}
		//对区间进行排序，默认是按照每个区间的第一个元素（起始位置）进行升序排序。
		sort(intervals.begin(), intervals.end());
		vector<vector<int>> ans;//用于存储合并后的区间。
		int n = intervals.size();
		for (int i = 0; i < n; ++i)
		{
			int left = intervals[i][0];
			int right = intervals[i][1];
			//另起一个
			if (ans.empty() || ans.back()[1] < left)
			{
				ans.push_back(intervals[i]);
			}
			else//合并
			{
				ans.back()[1] = max(ans.back()[1], right);
			}
		}
		return ans;
	}
	/*
	示例
	假设输入区间为 [[1,3],[2,6],[8,10],[15,18]]。
	排序后：输入已经是排序状态。
	[[1,3],[2,6],[8,10],[15,18]]
	合并过程：
	第一个区间 [1,3] 被添加到 merged。
	对于 [2,6]，它与 [1,3] 重叠，更新 [1,3] 为 [1,6]。
	[8,10] 没有重叠，直接添加。
	[15,18] 也没有重叠，直接添加。
	最终结果：合并后的区间为 [[1,6],[8,10],[15,18]]。
	*/

	//普通数组 - 转轮数组 - 189
	/*
	给定一个整数数组 nums，将数组中的元素向右轮转 k 个位置，其中 k 是非负数。

	示例 1:
	输入: nums = [1,2,3,4,5,6,7], k = 3
	输出: [5,6,7,1,2,3,4]
	解释:
	向右轮转 1 步: [7,1,2,3,4,5,6]
	向右轮转 2 步: [6,7,1,2,3,4,5]
	向右轮转 3 步: [5,6,7,1,2,3,4]

	示例 2:
	输入：nums = [-1,-100,3,99], k = 2
	输出：[3,99,-1,-100]
	解释: 
	向右轮转 1 步: [99,-1,-100,3]
	向右轮转 2 步: [3,99,-1,-100]
	*/
	//新添倒置函数
	void reverse(vector<int>& nums,int start,int end)
	{
		while (start < end)
		{
			swap(nums[start], nums[end]);
			start++;
			end--;
		}
	}

	void rotate(vector<int>& nums, int k) 
	{
		int n = nums.size();
		/* 方法二 时间复杂度：O(n)，其中 n 为数组的长度。每个元素被翻转两次，一共 n 个元素，因此总时间复杂度为 O(2n)=O(n)。 空间复杂度：O(1)。 */
		k %= n;
		reverse(nums, 0, n - 1);
		reverse(nums, 0, k - 1);
		reverse(nums, k, n - 1);
	}
	/*
	示例
	假设 nums = [1, 2, 3, 4, 5]，k = 2：
	k %= 5，结果仍为 k = 2。
	反转整个数组：reverse(nums, 0, 4)，结果为 [5, 4, 3, 2, 1]。
	反转前 k 个元素：reverse(nums, 0, 1)，结果为 [4, 5, 3, 2, 1]。
	反转剩下的元素：reverse(nums, 2, 4)，结果为 [4, 5, 1, 2, 3]。
	*/



	//普通数组 - 除自身以外数组的乘积 - 238
	/*
	给你一个整数数组 nums，返回 数组 answer ，其中 answer[i] 等于 nums 中除 nums[i] 之外其余各元素的乘积 。
	题目数据 保证 数组 nums之中任意元素的全部前缀元素和后缀的乘积都在  32 位 整数范围内。
	请 不要使用除法，且在 O(n) 时间复杂度内完成此题。

	示例 1:
	输入: nums = [1,2,3,4]
	输出: [24,12,8,6]
	示例 2:
	输入: nums = [-1,1,0,-3,3]
	输出: [0,0,9,0,0]
	*/
	vector<int> productExceptSelf(vector<int>& nums)
	{
		int n = nums.size();
		vector<int> ans(n);

		
		//计算每个索引 i 左侧所有元素的乘积。
		/*
		假设 nums = [1, 2, 3, 4]，经过这个循环后：
		answer[0] = 1
		answer[1] = 1 * 1 = 1
		answer[2] = 2 * 1 = 2
		answer[3] = 3 * 2 = 6
		此时 answer 变为 [1, 1, 2, 6]，表示左侧乘积。
		*/
		ans[0] = 1;
		for (int i = 1; i < n; i++)
		{
			ans[i] = nums[i - 1] * ans[i - 1];
		}
		
		//计算每个索引 i 右侧所有元素的乘积。
		/*
		继续用 nums = [1, 2, 3, 4]：
		i = 3，R = 1，answer[3] = 6 * 1 = 6，更新 R = 4。
		i = 2，R = 4，answer[2] = 2 * 4 = 8，更新 R = 12。
		i = 1，R = 12，answer[1] = 1 * 12 = 12，更新 R = 24。
		i = 0，R = 24，answer[0] = 1 * 24 = 24。
		*/
		int R = 1;
		for (int i = n - 2; i >= 0; i--)
		{
			R *= nums[i+1];
			ans[i] = ans[i] * R;
		}
		return ans;
	}

	//普通数组 - 缺失的第一个正数 - 41
	/*
	给你一个未排序的整数数组 nums ，请你找出其中没有出现的最小的正整数。

	请你实现时间复杂度为 O(n) 并且只使用常数级别额外空间的解决方案。

	示例 1：
	输入：nums = [1,2,0]
	输出：3
	解释：范围 [1,2] 中的数字都在数组中。

	示例 2：
	输入：nums = [3,4,-1,1]
	输出：2
	解释：1 在数组中，但 2 没有。

	示例 3：
	输入：nums = [7,8,9,11,12]
	输出：1
	解释：最小的正数 1 没有出现。
	*/

	int firstMissingPositive(vector<int>& nums) 
	{
		//这段代码的目的是将数组中的正整数重新排列，使得每个正整数 x 位于索引 x - 1 的位置上。
		int n = nums.size();
		for (int i = 0; i < n; i++)
		{
			while (nums[i] >0 &&nums[i]<=n && nums[nums[i]-1] != nums[i])
			{
				swap(nums[nums[i] - 1], nums[i]);
			}
		}

		for (int i = 0; i < n; i++)
		{
			if (nums[i] != i + 1)
			{
				return i + 1;
			}
		}
		return n + 1;
	}
	/*
	例如nums = [3, 4, -1, 1]，在第一个函数中，最终数组可能会变为 [1, -1, 3, 4] 或者其他形态，但此时 1 已经在了正确的位置上。
	*/


};

////*******************************************      矩阵     ********************************************////
class Solution_Matrix {
public:
	//矩阵置零 - 73
	/*
	给定一个 m x n 的矩阵，如果一个元素为 0 ，则将其所在行和列的所有元素都设为 0 。请使用 原地 算法。
	示例 1：
	输入：matrix = [[1,1,1],[1,0,1],[1,1,1]]
	输出：[[1,0,1],[0,0,0],[1,0,1]]

	示例 2：
	输入：matrix = [[0,1,2,0],[3,4,5,2],[1,3,1,5]]
	输出：[[0,0,0,0],[0,4,5,0],[0,3,1,0]]
*/
	void setZeroes(vector<vector<int>>& matrix) 
	{
		int m = matrix.size();//行数
		int n = matrix[0].size();//列数
		vector<bool> row(m);
		vector<bool> col(n);
		//标记0所在位置
		for (int i = 0; i < m; i++)
		{
			for (int j = 0; j < n; j++)
			{
				if (!matrix[i][j])
				{
					row[i] = col[j] = true;
				}
			}
		}
		for (int i = 0; i < m; i++)
		{
			for (int j = 0; j < n; j++)
			{
				if (row[i] || col[j])
				{
					matrix[i][j] = 0;
				}
			}
		}
	}

	//螺旋矩阵 - 54
	/*
	给你一个 m 行 n 列的矩阵 matrix ，请按照 顺时针螺旋顺序 ，返回矩阵中的所有元素。
	示例 1：
	输入：matrix = [[1,2,3],[4,5,6],[7,8,9]]
	输出：[1,2,3,6,9,8,7,4,5]

	示例 2：
	输入：matrix = [[1,2,3,4],[5,6,7,8],[9,10,11,12]]
	输出：[1,2,3,4,8,12,11,10,9,5,6,7]
	*/
	vector<int> spiralOrder(vector<vector<int>>& matrix) 
	{
		int row = matrix.size();
		int col = matrix[0].size();

		//处理空矩阵
		//if (row == 0 || col == 0)
		//{
		//	return{};
		//}
		//用于存储按螺旋顺序遍历的元素。
		vector<int> ans;
		int left = 0;
		int right = col - 1;
		int top = 0;
		int bottom = row - 1;

		while (left<=right && top<=bottom)
		{
			//从左到右
			for (int i = left; i <= right; i++)
			{
				ans.push_back(matrix[top][i]);
			}
			//从上到下
			for (int i = top + 1; i <= bottom; i++)
			{
				ans.push_back(matrix[i][right]);
			}
			
			if (left < right && top < bottom)
			{
				//从右到左（如果有效）
				for (int i = right - 1; i >= left; i--)
				{
					ans.push_back(matrix[bottom][i]);
				}
				//从下到上（如果有效）
				for (int i = bottom - 1; i > top; i--)
				{
					ans.push_back(matrix[i][left]);
				}
			}
			left++;
			right--;
			top++;
			bottom--;
		}
		return ans;
	}
	/*
	假设输入的矩阵为：
	1 2 3
	4 5 6
	7 8 9
	遍历过程
	第一轮：

	从左到右：1, 2, 3
	从上到下：6
	从右到左：5
	从下到上：4
	当前结果：1, 2, 3, 6, 9, 8, 7, 4, 5
	更新边界：

	left = 1, right = 1, top = 1, bottom = 1
	第二轮：

	从左到右：5
	当前结果：1, 2, 3, 6, 9, 8, 7, 4, 5

	1 2 3 6 9 8 7 4 5
	*/


	//旋转图像 - 48
	/*
	给定一个 n × n 的二维矩阵 matrix 表示一个图像。请你将图像顺时针旋转 90 度。
	你必须在 原地 旋转图像，这意味着你需要直接修改输入的二维矩阵。请不要 使用另一个矩阵来旋转图像。
	示例 1：
	输入：matrix = [[1,2,3],[4,5,6],[7,8,9]]
	输出：[[7,4,1],[8,5,2],[9,6,3]]
	
	示例 2：
	输入：matrix = [[5,1,9,11],[2,4,8,10],[13,3,6,7],[15,14,12,16]]
	输出：[[15,13,2,5],[14,3,4,1],[12,6,8,9],[16,7,10,11]]
	*/
	void rotate(vector<vector<int>>& matrix) 
	{
		int n = matrix.size();
		//先水平翻转
		for (int i = 0; i < n / 2; i++)
		{
			for (int j = 0; j < n; j++)
			{
				swap(matrix[i][j], matrix[n - i - 1][j]);
			}
		}
		//主对角线翻转
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < i; j++)
			{
				swap(matrix[i][j], matrix[j][i]);
			}
		}
	}
	/*
	matrix[0][0] (1) -> matrix_new[0][2] (新位置)
	matrix[0][1] (2) -> matrix_new[1][2]
	matrix[0][2] (3) -> matrix_new[2][2]
	matrix[1][0] (4) -> matrix_new[0][1]
	matrix[1][1] (5) -> matrix_new[1][1]
	matrix[1][2] (6) -> matrix_new[2][1]
	matrix[2][0] (7) -> matrix_new[0][0]
	matrix[2][1] (8) -> matrix_new[1][0]
	matrix[2][2] (9) -> matrix_new[2][0]
	*/

	//搜索二维矩阵Ⅱ - 240
	/*
	编写一个高效的算法来搜索 m x n 矩阵 matrix 中的一个目标值 target 。该矩阵具有以下特性：

	每行的元素从左到右升序排列。
	每列的元素从上到下升序排列。
	示例 1：
	输入：matrix = [[1,4,7,11,15],[2,5,8,12,19],[3,6,9,16,22],[10,13,14,17,24],[18,21,23,26,30]], target = 5
	输出：true

	示例 2：
	输入：matrix = [[1,4,7,11,15],[2,5,8,12,19],[3,6,9,16,22],[10,13,14,17,24],[18,21,23,26,30]], target = 20
	输出：false
	*/

	bool searchMatrix(vector<vector<int>>& matrix, int target)
	{
		//二分查找
		//for (const auto& row : matrix)
		//{
		//	//lower_bound 是 C++ STL 提供的一个函数，用于在已排序的范围内查找第一个不小于 target 的元素的位置。
		//	auto it = lower_bound(row.begin(), row.end(), target);
		//	if (it != row.end() && *it == target)
		//	{
		//		return true;
		//	}
		//}
		//return false;


		//Z 字形查找
		int m = matrix.size();
		int n = matrix[0].size();
		int x = 0;
		int y = n - 1;
		while (x<m && y>=0)
		{
			if (matrix[x][y] == target)
			{
				return true;
			}
			if (matrix[x][y] > target)
			{
				y--;//向左移动
			}
			else
			{
				x++;//向下移动
			}
		}
		return false;

	}
	/*
	示例
	假设有一个矩阵：

	1  3  5  7
	10 11 16 20
	23 30 34 60
	如果我们要查找 target = 3：

	初始化 x = 0, y = 3，检查 matrix[0][3]（值为 7），7 > 3，所以向左移动 y--。
	更新 y = 2，检查 matrix[0][2]（值为 5），5 > 3，继续向左移动 y--。
	更新 y = 1，检查 matrix[0][1]（值为 3），找到了 target，返回 true。
	*/
};


////*******************************************      链表     ********************************************////
class Solution_ListNode 
{
public:
	//相交链表 - 160
	/*
	给你两个单链表的头节点 headA 和 headB ，请你找出并返回两个单链表相交的起始节点。如果两个链表不存在相交节点，返回 null 。
	图示两个链表在节点 c1 开始相交：
	示例1：
	输入：intersectVal = 8, listA = [4,1,8,4,5], listB = [5,6,1,8,4,5], skipA = 2, skipB = 3
	输出：Intersected at '8'
	解释：相交节点的值为 8 （注意，如果两个链表相交则不能为 0）。
	从各自的表头开始算起，链表 A 为 [4,1,8,4,5]，链表 B 为 [5,6,1,8,4,5]。
	在 A 中，相交节点前有 2 个节点；在 B 中，相交节点前有 3 个节点。
	— 请注意相交节点的值不为 1，因为在链表 A 和链表 B 之中值为 1 的节点 (A 中第二个节点和 B 中第三个节点) 是不同的节点。换句话说，它们在内存中指向两个不同的位置，而链表 A 和链表 B 中值为 8 的节点 (A 中第三个节点，B 中第四个节点) 在内存中指向相同的位置。
	
	示例2：
	输入：intersectVal = 2, listA = [1,9,1,2,4], listB = [3,2,4], skipA = 3, skipB = 1
	输出：Intersected at '2'
	解释：相交节点的值为 2 （注意，如果两个链表相交则不能为 0）。
	从各自的表头开始算起，链表 A 为 [1,9,1,2,4]，链表 B 为 [3,2,4]。
	在 A 中，相交节点前有 3 个节点；在 B 中，相交节点前有 1 个节点。

	示例3：
	输入：intersectVal = 0, listA = [2,6,4], listB = [1,5], skipA = 3, skipB = 2
	输出：No intersection
	解释：从各自的表头开始算起，链表 A 为 [2,6,4]，链表 B 为 [1,5]。
	由于这两个链表不相交，所以 intersectVal 必须为 0，而 skipA 和 skipB 可以是任意值。
	这两个链表不相交，因此返回 null 。
	*/
	struct ListNode1 
	{
		int val;//节点的值
		ListNode1* next;//指向下一个节点的指针
		//构造函数，初始化节点的值和指针

		ListNode1(int x) : val(x), next(NULL) {}
	};

	ListNode1* getIntersectionNode(ListNode1* headA, ListNode1* headB) 
	{
		// 如果任一链表为空，返回 nullptr
		//if (headA == nullptr || headB == nullptr)
		//{
		//	return nullptr;
		//}
		// 指针 pA 初始化为链表 A 的头;指针 pB 初始化为链表 B 的头
		ListNode1* pA = headA;
		ListNode1* pB = headB;

		// 当两个指针不相等时，继续循环,最终会在交点处停止
		while (pA != pB)
		{
			pA = (pA == nullptr ? headB : pA->next);
			pB = (pB == nullptr ? headA : pB->next);
		}
		return pA;
	}


	//反转链表 - 206
	/*
	给你单链表的头节点 head ，请你反转链表，并返回反转后的链表。

	示例 1：
	输入：head = [1,2,3,4,5]
	输出：[5,4,3,2,1]

	示例 2：
	输入：head = [1,2]
	输出：[2,1]

	示例 3：
	输入：head = []
	输出：[]
	*/
	struct ListNode 
	{
		int val;
		ListNode* next;
		ListNode() : val(0), next(nullptr) {}
		ListNode(int x) : val(x), next(nullptr) {}
		ListNode(int x, ListNode* next) : val(x), next(next) {}
		
	};
	ListNode* reverseList(ListNode* head) 
	{
		ListNode* prev = nullptr;// 初始化前驱节点为 nullptr
		ListNode* curr = head; // 当前节点指向链表的头节点
		//当前节点不为空时
		while (curr)
		{
			ListNode* next = curr->next;// 保存当前节点的下一个节点
			curr->next = prev;// 将当前节点的 next 指向前驱节点
			prev = curr;// 更新前驱节点为当前节点
			curr = next; // 移动到下一个节点
		}
		return prev;// 返回新的头节点（原链表的尾节点）
	}
	/*
	示例说明
	假设我们有一个链表 1 -> 2 -> 3 -> 4 -> 5。
	初始状态:
	prev = nullptr
	curr = 1

	第一轮循环:
	next = 2（保存下一个节点）
	curr->next = prev（将 1 的 next 设置为 nullptr）
	更新状态:
	prev = 1
	curr = 2

	第二轮循环:
	next = 3
	curr->next = prev（将 2 的 next 设置为 1）
	更新状态:
	prev = 2
	curr = 3
	
	第三轮循环:
	next = 4
	curr->next = prev（将 3 的 next 设置为 2）
	更新状态:
	prev = 3
	curr = 4

	第四轮循环:
	next = 5
	curr->next = prev（将 4 的 next 设置为 3）
	更新状态:
	prev = 4
	curr = 5

	第五轮循环:
	next = nullptr
	curr->next = prev（将 5 的 next 设置为 4）
	更新状态:
	prev = 5
	curr = nullptr（结束循环）
	结果
	最终，链表的顺序被反转，返回的链表为 5 -> 4 -> 3 -> 2 -> 1。
	*/


	//回文链表 - 234
	/*
	给你一个单链表的头节点 head ，请你判断该链表是否为回文链表。如果是，返回 true ；否则，返回 false 。
	示例 1：
	输入：head = [1,2,2,1]
	输出：true
	
	示例 2：
	输入：head = [1,2]
	输出：false
	*/

	bool isPalindrome(ListNode* head) 
	{
		vector<int> vals;
		// 将链表的值存储到数组中
		while (head!=nullptr)
		{
			vals.emplace_back(head->val);
			head = head->next;
		}

		//使用双指针检查数组是否为回文
		int n = vals.size();
		for (int i = 0, j = n-1; i < j; ++i, --j)
		{
			if (vals[i] != vals[j])
			{
				return false;
			}
		}
		return true;
	}


	//环形链表 - 141
	/*
	给你一个链表的头节点 head ，判断链表中是否有环。

	如果链表中有某个节点，可以通过连续跟踪 next 指针再次到达，则链表中存在环。 为了表示给定链表中的环，评测系统内部使用整数 pos 来表示链表尾连接到链表中的位置（索引从 0 开始）。注意：pos 不作为参数进行传递 。仅仅是为了标识链表的实际情况。

	如果链表中存在环 ，则返回 true 。 否则，返回 false 。
	示例 1：
	输入：head = [3,2,0,-4], pos = 1
	输出：true
	解释：链表中有一个环，其尾部连接到第二个节点。
	
	示例 2：
	输入：head = [1,2], pos = 0
	输出：true
	解释：链表中有一个环，其尾部连接到第一个节点。
	
	示例 3：
	输入：head = [1], pos = -1
	输出：false
	解释：链表中没有环。
	*/
struct ListNode {
    int val;            // 节点值
    ListNode* next;     // 指向下一个节点的指针
    // 构造函数
    ListNode(int x) : val(x), next(nullptr) {}               // 默认构造
};
    //下面有main函数
	bool hasCycle(ListNode* head) {
        if (!head) return false;
        ListNode* slow = head;
        ListNode* fast = head->next;
        while (fast && fast->next) {
            if (slow == fast) return true; // 相遇 → 有环
            slow = slow->next;
            fast = fast->next->next;
        }
        return false; // 快指针到末尾 → 无环
    }

}



	//环形链表Ⅱ - 142
	/*
	给定一个链表的头节点  head ，返回链表开始入环的第一个节点。 如果链表无环，则返回 null。
	如果链表中有某个节点，可以通过连续跟踪 next 指针再次到达，则链表中存在环。 为了表示给定链表中的环，评测系统内部使用整数 pos 来表示链表尾连接到链表中的位置（索引从 0 开始）。如果 pos 是 -1，则在该链表中没有环。注意：pos 不作为参数进行传递，仅仅是为了标识链表的实际情况。
	不允许修改 链表。
	示例 1：
	输入：head = [3,2,0,-4], pos = 1
	输出：返回索引为 1 的链表节点
	解释：链表中有一个环，其尾部连接到第二个节点。

	示例 2：
	输入：head = [1,2], pos = 0
	输出：返回索引为 0 的链表节点
	解释：链表中有一个环，其尾部连接到第一个节点。

	示例 3：
	输入：head = [1], pos = -1
	输出：返回 null
	解释：链表中没有环。
	*/
	ListNode* detectCycle(ListNode* head) 
	{
		// 创建一个集合，用于存储已经访问过的节点
		unordered_set<ListNode*> st;

		//遍历链表 直到 head 为 nullptr。
		while (head != nullptr)
		{
			// 如果当前节点已在集合中，则链表有环
			if (st.find(head) != st.end())
			{
				return head;
			}
			st.insert(head);
			head = head->next;
		}
		return nullptr;
	}


	//合并两个有序链表 - 21
	/*
	将两个升序链表合并为一个新的 升序 链表并返回。新链表是通过拼接给定的两个链表的所有节点组成的。 
	示例 1：
	输入：l1 = [1,2,4], l2 = [1,3,4]
	输出：[1,1,2,3,4,4]
	
	示例 2：
	输入：l1 = [], l2 = []
	输出：[]
	
	示例 3：
	输入：l1 = [], l2 = [0]
	输出：[0]
	*/
	//递归：通过比较 list1 和 list2 当前节点的值，将值较小的节点加入到新链表中，并递归合并剩下的节点。
	ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) 
	{
		if (list1 == nullptr) return list2;
		if (list2 == nullptr) return list1;
		ListNode * hair = new ListNode;
		ListNode * temp = hair;
		ListNode * temp1 = list1;
		ListNode * temp2 = list2;
		while (temp1 != nullptr && temp2 != nullptr)
		{
			if (temp1->val <= temp2->val)
			{
				temp->next = temp1;
				temp1 = temp1->next;
			}
			else
			{
				temp->next = temp2;
				temp2 = temp2->next;
			}
			temp = temp->next;
		}
		if (temp1 != nullptr)
		{
			temp->next = temp1;
		}
		if (temp2 != nullptr)
		{
			temp->next = temp2;
		}
		return hair->next;
	}
	/*
	示例分析
	假设 l1 和 l2 如下：
	l1: 1 -> 3 -> 5
	l2: 2 -> 4 -> 6

	递归调用过程
	比较 l1 的值 1 和 l2 的值 2：1 < 2
	将 l1 的当前节点 1 加入合并后的链表。
	递归调用 mergeTwoLists(l1->next, l2)，即 mergeTwoLists(3 -> 5, 2 -> 4 -> 6)。
	比较 3 和 2：3 > 2

	将 l2 的当前节点 2 加入合并后的链表。
	递归调用 mergeTwoLists(l1, l2->next)，即 mergeTwoLists(3 -> 5, 4 -> 6)。
	比较 3 和 4：3 < 4

	将 l1 的当前节点 3 加入合并后的链表。
	递归调用 mergeTwoLists(l1->next, l2)，即 mergeTwoLists(5, 4 -> 6)。
	比较 5 和 4：5 > 4

	将 l2 的当前节点 4 加入合并后的链表。
	递归调用 mergeTwoLists(l1, l2->next)，即 mergeTwoLists(5, 6)。
	比较 5 和 6：5 < 6

	将 l1 的当前节点 5 加入合并后的链表。
	递归调用 mergeTwoLists(l1->next, l2)，即 mergeTwoLists(nullptr, 6)。
	l1 为空，返回 l2 当前节点 6，结束递归。

	合并结果链表：1 -> 2 -> 3 -> 4 -> 5 -> 6
	
	*/
	//迭代
	ListNode* mergeTwoLists_2(ListNode* l1, ListNode* l2) 
	{
		ListNode* preHead = new ListNode(-1);// 创建一个虚拟头节点，值为 -1
		ListNode* prev = preHead;// 用 prev 指针记录新链表的最后一个节点
		while (l1 != nullptr && l2 != nullptr)
		{
			if (l1->val < l2->val)
			{
				prev->next = l1;
				l1 = l1->next;
			}
			else
			{
				prev->next = l2; // 将 l2 当前节点加入新链表
				l2 = l2->next; // 将 l2 指针后移
			}
			prev = prev->next;
		}
		// 合并后 l1 和 l2 最多只有一个链表还未被合并完，直接将未合并的部分接到新链表末尾
		prev->next = (l1 == nullptr ? l2 : l1);
		return preHead->next;// 返回新链表的实际头节点，跳过虚拟头节点

	}


	//两数相加 - 2
	/*
	给你两个 非空 的链表，表示两个非负的整数。它们每位数字都是按照 逆序 的方式存储的，并且每个节点只能存储 一位 数字。

	请你将两个数相加，并以相同形式返回一个表示和的链表。

	你可以假设除了数字 0 之外，这两个数都不会以 0 开头。

	示例 1：
	输入：l1 = [2,4,3], l2 = [5,6,4]
	输出：[7,0,8]
	解释：342 + 465 = 807.

	示例 2：
	输入：l1 = [0], l2 = [0]
	输出：[0]

	示例 3：
	输入：l1 = [9,9,9,9,9,9,9], l2 = [9,9,9,9]
	输出：[8,9,9,9,0,0,0,1]
	*/
	ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) 
	{
		// 初始化结果链表的头节点和尾节点
		ListNode* head = nullptr;
		ListNode* tail = nullptr;
		int carry = 0;//表示进位值
		// 遍历 l1 和 l2 链表，直到两者都为空
		while (l1 || l2)
		{
			int n1 = l1 ? l1->val : 0;// 如果 l1 不为空，取其值，否则为 0
			int n2 = l2 ? l2->val : 0;
			int sum = n1 + n2 + carry;
			if (!head)
			{
				// 如果结果链表为空，创建新节点作为头节点和尾节点
				head = tail = new ListNode(sum % 10);
			}
			else
			{
				tail->next = new ListNode(sum % 10);
				tail = tail->next;
			}
			//更新进位值
			carry = sum / 10;

			if (l1)
			{
				l1 = l1->next;// 移动到下一个节点
			}
			if (l2)
			{
				l2 = l2->next;// 移动到下一个节点
			}
		}
		// 如果最后进位不为 0，创建新节点存储进位值
		if (carry > 0)
		{
			tail->next = new ListNode(carry);
		}
		return head;
	}
	/*
	示例分析
	假设 l1 和 l2 表示以下数字：

	l1: 2 -> 4 -> 3（表示数字 342）
	l2: 5 -> 6 -> 4（表示数字 465）
	加法过程如下：

	个位：2 + 5 + 0 = 7，没有进位

	结果链表：7
	十位：4 + 6 + 0 = 10，进位 1

	结果链表：7 -> 0
	百位：3 + 4 + 1 = 8，没有进位

	结果链表：7 -> 0 -> 8
	最后结果链表：7 -> 0 -> 8（表示数字 807）。
	*/


	//删除链表的倒数第N个结点 - 19
	/*
	给你一个链表，删除链表的倒数第 n 个结点，并且返回链表的头结点。

	示例 1：
	输入：head = [1,2,3,4,5], n = 2
	输出：[1,2,3,5]

	示例 2：
	输入：head = [1], n = 1
	输出：[]

	示例 3：
	输入：head = [1,2], n = 1
	输出：[1]
	*/
	ListNode* removeNthFromEnd(ListNode* head, int n) 
	{
		//栈 - 先入后出
		//创建虚拟节点，其 next 指向链表的头节点 head。这样即使删除头节点，链表操作也会更简单。
		//虚拟节点有助于简化链表边界条件的处理，例如删除第一个节点。
		ListNode* dummy = new ListNode(0, head);
		stack<ListNode*> stk;// 创建一个栈，用来保存链表中的节点
		ListNode* cur = dummy;// 从虚拟节点开始遍历链表
		// 将链表的所有节点压入栈中
		while (cur)
		{
			stk.push(cur);
			cur = cur->next;
		}
		// 弹出栈顶 n 个节点，这样栈顶就是要删除节点的前一个节点
		for (int i = 0; i < n; ++i)
		{
			stk.pop();
		}
		// 获取要删除节点的前一个节点
		ListNode* prev = stk.top();
		prev->next = prev->next->next;// 删除目标节点：跳过该节点
		return dummy->next;  // 返回新链表的头节点
	}
	/*
	示例
	假设链表为 1 -> 2 -> 3 -> 4 -> 5，并且 n = 2，我们要删除倒数第 2 个节点（节点 4）。操作过程如下：

	初始化虚拟节点：
	链表变为 0 -> 1 -> 2 -> 3 -> 4 -> 5，其中 0 是虚拟节点。

	遍历链表并压入栈：
	栈中的节点依次为 [0, 1, 2, 3, 4, 5]。

	弹出栈顶节点：
	弹出栈顶 2 次，剩余栈为 [0, 1, 2, 3]。栈顶节点 3 是要删除节点 4 的前一个节点。

	删除节点：
	将 3->next 指向 5，链表变为 0 -> 1 -> 2 -> 3 -> 5。

	返回结果：
	返回 dummy->next，即链表头节点 1，最终链表为 1 -> 2 -> 3 -> 5。
	*/


	//两两交换链表中的节点 - 24
	/*
	给你一个链表，两两交换其中相邻的节点，并返回交换后链表的头节点。
	你必须在不修改节点内部的值的情况下完成本题（即，只能进行节点交换）。

	示例 1：
	输入：head = [1,2,3,4]
	输出：[2,1,4,3]

	示例 2：
	输入：head = []
	输出：[]
	
	示例 3：
	输入：head = [1]
	输出：[1]
	*/
	ListNode* swapPairs(ListNode* head) 
	{
		//递归
		if (head == nullptr || head->next == nullptr)
		{
			return head;
		}
		ListNode* newHead = head->next;//2
		head->next = swapPairs(newHead->next);//1->【3，4】
		newHead->next = head;//2->1->
		return newHead;
	}
	/*
	示例
	假设链表为 1 -> 2 -> 3 -> 4，操作步骤如下：

	第一次递归（处理 1 和 2）：
	head = 1
	newHead = 2
	递归调用 swapPairs(3) 对后续链表 3 -> 4 进行处理。

	第二次递归（处理 3 和 4）：
	head = 3
	newHead = 4
	递归调用 swapPairs(nullptr)，返回 nullptr。
	head->next = nullptr
	newHead->next = head，此时链表为 4 -> 3

	回到第一次递归：
	head->next = 4，链接后续已交换的链表。
	newHead->next = head，此时链表为 2 -> 1 -> 4 -> 3
	最终返回 2 -> 1 -> 4 -> 3，即完成成对交换。
	*/


	//K个一组翻转的链表 - 25 - 困难
	/*
	给你链表的头节点 head ，每 k 个节点一组进行翻转，请你返回修改后的链表。
	k 是一个正整数，它的值小于或等于链表的长度。如果节点总数不是 k 的整数倍，那么请将最后剩余的节点保持原有顺序。
	你不能只是单纯的改变节点内部的值，而是需要实际进行节点交换。
	示例 1：
	输入：head = [1,2,3,4,5], k = 2
	输出：[2,1,4,3,5]

	示例 2：
	输入：head = [1,2,3,4,5], k = 3
	输出：[3,2,1,4,5]
	*/

	pair <ListNode*, ListNode*> myReverse(ListNode* head , ListNode* tail)
	{
		//prev 初始化为 tail->next，在翻转过程中，prev 将逐步成为当前节点的前驱，从而形成一个新的链表方向。
		ListNode* prev = tail->next;
		//p 指向当前要处理的节点，初始时指向子链表的起始节点 head。在每次循环中，p 会逐步向前推进并翻转节点指针。
		ListNode* p = head;
		while (prev != tail)
		{
			ListNode* nex = p->next;
			p->next = prev;
			prev = p;
			p = nex;
		}
		return {tail , head};
	}
	/*
	举例说明
	假设子链表是 1 -> 2 -> 3 -> 4，需要翻转整个链表部分。

	初始状态：
	head 指向 1，tail 指向 4。
	prev 指向 tail->next（即链表中 4 后面的节点，可能是 nullptr）。

	第一次循环：
	nex 保存 p->next，即 2。
	p->next = prev，即 1 指向 prev。
	更新 prev = p，即 prev 移动到 1。
	更新 p = nex，即 p 移动到 2。
	现在链表片段变为 1 <- 2 3 4。

	继续循环直到 prev == tail。

	最终返回：
	新的头是原来的尾，即 4。
	新的尾是原来的头，即 1。
	因此，该函数成功返回了翻转后的链表片段的新头和新尾。
	
	*/
	ListNode* reverseKGroup(ListNode* head, int k) 
	{
		ListNode* hair = new ListNode(0);//创建一个哨兵节点 hair（值为 0），它的 next 指向链表头节点 head，用于简化边界条件。
		hair->next = head;
		ListNode* pre = hair;


		while (head)
		{
			ListNode* tail = pre;//尾初始化到头
			//判断是否需要继续翻转
			for (int i = 0; i < k; i++)
			{
				tail = tail->next;
				if (!tail)
				{
					return hair->next;
				}
			}
			ListNode* nex = tail->next;
			//tie(head, tail) 是 C++ 中一种简洁的解构赋值语法，用于将一个 pair 类型的返回值分别赋给 head 和 tail。
			tie(head, tail) = myReverse(head, tail);

			//将翻转后的子链表接回原链表：
			pre->next = head;//pre->next 指向新的 head
			tail->next = nex;//tail->next 指向 nex，接回未翻转部分。
			pre = tail;//移动到下一个待处理部分。
			head = pre->next;//移动到下一个待处理部分。
		}
		return hair->next;
	}

	/*
	示例
	假设链表为 1 -> 2 -> 3 -> 4 -> 5 且 k = 2。

	第一次循环：
	head = 1，pre = hair。
	找到 k=2 个节点范围 1 -> 2。
	翻转 1 -> 2，得到 2 -> 1。
	接回链表，更新 pre 和 head，此时链表为 2 -> 1 -> 3 -> 4 -> 5。
	
	第二次循环：
	head = 3，pre = 1。
	找到 k=2 个节点范围 3 -> 4。
	翻转 3 -> 4，得到 4 -> 3。
	接回链表，更新 pre 和 head，此时链表为 2 -> 1 -> 4 -> 3 -> 5。
	
	第三次循环：
	head = 5，pre = 3。
	剩余节点不足 k，停止循环。
	最终返回 2 -> 1 -> 4 -> 3 -> 5。
	*/



	//随机链表的复制 - 138
	/*
	给你一个长度为 n 的链表，每个节点包含一个额外增加的随机指针 random ，该指针可以指向链表中的任何节点或空节点。
	构造这个链表的 深拷贝。 深拷贝应该正好由 n 个 全新 节点组成，其中每个新节点的值都设为其对应的原节点的值。
	新节点的 next 指针和 random 指针也都应指向复制链表中的新节点，并使原链表和复制链表中的这些指针能够表示相同的链表状态。
	复制链表中的指针都不应指向原链表中的节点 。
	例如，如果原链表中有 X 和 Y 两个节点，其中 X.random --> Y 。那么在复制链表中对应的两个节点 x 和 y ，同样有 x.random --> y 。
	返回复制链表的头节点。
	用一个由 n 个节点组成的链表来表示输入/输出中的链表。每个节点用一个 [val, random_index] 表示：
	val：一个表示 Node.val 的整数。
	random_index：随机指针指向的节点索引（范围从 0 到 n-1）；如果不指向任何节点，则为  null 。
	你的代码 只 接受原链表的头节点 head 作为传入参数。

	示例 1：
	输入：head = [[7,null],[13,0],[11,4],[10,2],[1,0]]
	输出：[[7,null],[13,0],[11,4],[10,2],[1,0]]

	示例 2：
	输入：head = [[1,1],[2,1]]
	输出：[[1,1],[2,1]]

	示例 3：
	输入：head = [[3,null],[3,0],[3,null]]
	输出：[[3,null],[3,0],[3,null]]
	*/

	class Node 
	{
	public:
		int val;
		Node* next;
		Node* random;

		Node(int _val) 
		{
			val = _val;
			next = NULL;
			random = NULL;
		}
	};

	//用于存储原链表节点与新链表节点的映射关系。
	unordered_map<Node*, Node*> mp;

	Node* copyRandomList(Node* head) 
	{
		if (head == nullptr)
		{
			return nullptr;
		}
		if (!mp.count(head))
		{
			Node* headNew = new Node(head->val);//创建一个新节点 headNew，该节点的值与原始节点 head 相同（head->val）。
			//将新创建的节点 headNew 存入 cachedNode 哈希表，head 作为键，headNew 作为值。
			//这样以后如果再次遇到这个节点（通过随机指针或者其他递归路径），就可以直接返回缓存的节点。
			mp[head] = headNew;
			//递归
			headNew->next = copyRandomList(head->next);
			headNew->random = copyRandomList(head->random);
		}
		return mp[head];
	}
	/*
	举个例子
	假设有一个链表如下：
	rust
	复制代码
	1 -> 2 -> 3 -> 4
	|    |    |    |
	v    v    v    v
	2 -> 3 -> 4 -> 1
	节点的 random 指针指向其他节点，形成一个循环结构。
	假设链表的 head 指向 1，random 指向 2。
	函数 copyRandomList 会递归调用，首先复制节点 1，然后复制 2、3、4。
	在递归复制过程中，遇到已经被复制的节点（比如 2 指向 1，3 指向 2），就会从哈希表中返回已复制的节点，避免重复创建。
	最终返回的新链表会与原链表结构相同，且每个节点的 random 指针也会正确地指向新链表中的相应节点。
	*/


	//排序链表 - 148
	/*
	给你链表的头结点 head ，请将其按 升序 排列并返回 排序后的链表 。
	示例 1：
	输入：head = [4,2,1,3]
	输出：[1,2,3,4]

	示例 2：
	输入：head = [-1,5,3,4,0]
	输出：[-1,0,3,4,5]

	示例 3：
	输入：head = []
	输出：[]
	*/

	ListNode* sortList(ListNode* head) 
	{
		return sortList(head, nullptr);
	}
	ListNode* sortList(ListNode* head, ListNode* tail)
	{
		if (head == nullptr)
		{
			return head;
		}
		if (head->next == tail)
		{
			head->next = nullptr;
			return head;
		}
		//我们通过使用快慢指针（slow 和 fast）来找到链表的中间节点。
		//slow 每次移动一个节点，fast 每次移动两个节点。当 fast 到达尾部时，slow 正好指向中间节点。
		ListNode* slow = head;
		ListNode* fast = head;
		while (fast != tail)
		{
			slow = slow->next;
			fast = fast->next;
			if (fast != tail)
			{
				fast = fast->next;
			}
		}
		ListNode* mid = slow;//slow 是链表的中点，mid 也是链表的中点（即递归将链表分成两部分的分界点）。

		//递归!分别将左侧、右侧排序
		return merge(sortList(head, mid), sortList(mid, tail));
	}

	ListNode* merge(ListNode* head1, ListNode* head2)
	{
		if (head1 == nullptr) return head2;
		else if (head2 == nullptr) return head1;
		else if (head1->val < head2->val)
		{
			head1->next = merge(head1->next, head2);
			return head1;
		}
		else
		{
			head2->next = merge(head1, head2->next);
			return head2;
		}
	}
	/*
	假设我们有一个链表：
	4 -> 2 -> 1 -> 3

	初始链表：rust
	4 -> 2 -> 1 -> 3

	步骤 1：分割链表
	首先，归并排序会递归地将链表分割成两部分。为了找到中间节点，我们使用快慢指针：
	初始时，head = 4 -> 2 -> 1 -> 3。
	使用快慢指针，慢指针 slow 指向 4，快指针 fast 指向 4 和 1：
	slow 步伐：4 -> 2 -> 1
	fast 步伐：4 -> 1 -> null 所以，慢指针停在 2，fast 指针停在尾部。

	步骤 2：分割链表为两部分
	在这个步骤中，我们将链表分成两部分：
	左半部分：4 -> 2
	右半部分：1 -> 3

	步骤 3：递归排序
	我们分别递归地对这两个子链表进行排序。
	对左半部分 4 -> 2 进行排序：
	分割 4 -> 2：
	slow 指向 4，fast 指向 4 和 null。分割点是 4。
	结果：4 和 2 各自成为单独的链表。
	对 4 和 2 排序：
	由于它们是单独的节点，它们已经排好序。
	合并排序后的链表 4 和 2：
	归并排序后，2 -> 4。
	对右半部分 1 -> 3 进行排序：
	分割 1 -> 3：
	slow 指向 1，fast 指向 1 和 null。分割点是 1。
	结果：1 和 3 各自成为单独的链表。
	对 1 和 3 排序：
	它们也是单独的节点，已经排好序。
	合并排序后的链表 1 和 3：
	归并排序后，1 -> 3。

	步骤 4：合并左右两部分
	现在，我们需要将排序好的 2 -> 4 和 1 -> 3 合并成一个有序链表。
	比较 2 和 1：
	由于 1 < 2，我们将 1 放入结果链表。
	结果链表：1
	继续比较：2 和 3。
	比较 2 和 3：
	由于 2 < 3，我们将 2 放入结果链表。
	结果链表：1 -> 2
	继续比较：4 和 3。
	比较 4 和 3：
	由于 3 < 4，我们将 3 放入结果链表。
	结果链表：1 -> 2 -> 3
	继续比较：4 和 null。
	将剩余的 4 放入结果链表：
	结果链表：1 -> 2 -> 3 -> 4
	最终排序后的链表：rust
	1 -> 2 -> 3 -> 4
	*/


	//合并K个升序链表 - 23
	/*
	给你一个链表数组，每个链表都已经按升序排列。
	请你将所有链表合并到一个升序链表中，返回合并后的链表。

	示例 1：
	输入：lists = [[1,4,5],[1,3,4],[2,6]]
	输出：[1,1,2,3,4,4,5,6]
	解释：链表数组如下：
	[
	  1->4->5,
	  1->3->4,
	  2->6
	]
	将它们合并到一个有序链表中得到。
	1->1->2->3->4->4->5->6

	示例 2：
	输入：lists = []
	输出：[]

	示例 3：
	输入：lists = [[]]
	输出：[]
	*/

	//先合并两个已排序链表
	ListNode* mergeTwoLists_3(ListNode* head1, ListNode* head2)
	{
		if (head1 == nullptr) return head2;
		else if (head2 == nullptr) return head1;
		else if (head1->val < head2->val)
		{
			head1->next = mergeTwoLists_3(head1->next, head2);
			return head1;
		}
		else
		{
			head2->next = mergeTwoLists_3(head1, head2->next);
			return head2;
		}
	}

	ListNode* mergeKLists(vector<ListNode*>& lists) 
	{
		ListNode* ans = nullptr;
		//遍历所有链表，通过逐个合并
		for (size_t i = 0; i < lists.size(); i++)
		{
			ans = mergeTwoLists_3(ans, lists[i]);
		}
		return ans;
	}

};


////*******************************************    LRU缓存     ********************************************////
struct DLinkedNode
{
	int key, value;
	//分别指向前一个节点和后一个节点，组成双向链表结构。
	DLinkedNode* prev;
	DLinkedNode* next;

	DLinkedNode() : key(0), value(0), prev(nullptr), next(nullptr) {}
	DLinkedNode(int _key, int _value) : key(_key),value(_value),prev(nullptr), next(nullptr) {}
};
class LRUCache 
{
	//LRU缓存 - 146
	/*
	请你设计并实现一个满足  LRU (最近最少使用) 缓存 约束的数据结构。
	实现 LRUCache 类：
	LRUCache(int capacity) 以 正整数 作为容量 capacity 初始化 LRU 缓存
	int get(int key) 如果关键字 key 存在于缓存中，则返回关键字的值，否则返回 -1 。
	void put(int key, int value) 如果关键字 key 已经存在，则变更其数据值 value ；如果不存在，则向缓存中插入该组 key-value 。如果插入操作导致关键字数量超过 capacity ，则应该 逐出 最久未使用的关键字。
	函数 get 和 put 必须以 O(1) 的平均时间复杂度运行。

	示例：
	输入
	["LRUCache", "put", "put", "get", "put", "get", "put", "get", "get", "get"]
	[[2], [1, 1], [2, 2], [1], [3, 3], [2], [4, 4], [1], [3], [4]]
	输出
	[null, null, null, 1, null, -1, null, -1, 3, 4]

	解释
	LRUCache lRUCache = new LRUCache(2);
	lRUCache.put(1, 1); // 缓存是 {1=1}
	lRUCache.put(2, 2); // 缓存是 {1=1, 2=2}
	lRUCache.get(1);    // 返回 1
	lRUCache.put(3, 3); // 该操作会使得关键字 2 作废，缓存是 {1=1, 3=3}
	lRUCache.get(2);    // 返回 -1 (未找到)
	lRUCache.put(4, 4); // 该操作会使得关键字 1 作废，缓存是 {4=4, 3=3}
	lRUCache.get(1);    // 返回 -1 (未找到)
	lRUCache.get(3);    // 返回 3
	lRUCache.get(4);    // 返回 4
	*/
private:
	unordered_map<int, DLinkedNode*> cache;
	DLinkedNode* head;
	DLinkedNode* tail;
	int size;
	int capacity;
public:
	LRUCache(int capacity) :capacity(capacity),size(0)
	{
		// 使用伪头部和伪尾部节点
		head = new DLinkedNode();
		tail = new DLinkedNode();
		head->next = tail;
		tail->prev = head;
	}
	// 禁用拷贝构造和赋值
	LRUCache(const LRUCache&) = delete;
	LRUCache& operator=(const LRUCache&) = delete;

	~LRUCache() {
		// 释放所有链表节点
		DLinkedNode* curr = head;
		while (curr) {
			DLinkedNode* next = curr->next;
			delete curr;
			curr = next;
		}
	}
	//get 方法
	int get(int key) 
	{
		if (!cache.count(key))
		{
			return -1;
		}
		DLinkedNode* node = cache[key];
		moveToHead(node);
		return node->value;
	}
	//put 方法
	void put(int key, int value) 
	{
		if (!cache.count(key))
		{
			DLinkedNode* node = new DLinkedNode(key, value);
			cache[key] = node;
			addToHead(node);
			size++;
			if (size > capacity)
			{
				DLinkedNode* removed = removeTail();
				cache.erase(removed->key);
				delete removed;
				size--;
			}
		}
		else
		{
			DLinkedNode* node = cache[key];
			node->value = value;
			moveToHead(node);
		}
	}
	//将节点 node 添加到链表的头部。
	void addToHead(DLinkedNode* node)
	{
		node->prev = head;
		node->next = head->next;
		head->next->prev = node;
		head->next = node;
	}
	//从链表中移除一个节点。通过修改前后节点的 next 和 prev 指针，将 node 从链表中断开。
	void removeNode(DLinkedNode* node)
	{
		node->prev->next = node->next;
		node->next->prev = node->prev;
	}
	//将指定的节点移到链表头部。 通过先移除该节点，再将其添加到头部，表示该节点最近被使用。
	void moveToHead(DLinkedNode* node)
	{
		removeNode(node);
		addToHead(node);
	}
	//功能：移除并返回链表中的尾部节点（最久未使用的节点）。 这里使用 tail->prev 获取尾部节点，移除该节点后返回。
	DLinkedNode* removeTail()
	{
		DLinkedNode* node = tail->prev;
		removeNode(node);
		return node;
	}


};


////*******************************************     二叉树     ********************************************////
struct TreeNode 
{
	int val;
	TreeNode* left;
	TreeNode* right;
	TreeNode() : val(0), left(nullptr), right(nullptr) {}
	TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
	TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
	
};
class Solution_Tree
{
public:
	//二叉树的中序遍历 - 94（中序遍历的顺序是：左子树 -> 当前节点 -> 右子树。）
	/*
	给定一个二叉树的根节点 root ，返回 它的 中序 遍历 。

	示例 1：
	输入：root = [1,null,2,3]
	输出：[1,3,2]

	示例 2：
	输入：root = []
	输出：[]

	示例 3：
	输入：root = [1]
	输出：[1]
	*/
	void inorder(TreeNode* root, vector<int>& ans)
	{
		if (!root) return;
		inorder(root->left, ans);
		ans.push_back(root->val);
		inorder(root->right, ans);
	}

	vector<int> inorderTraversal(TreeNode* root) 
	{
		vector<int> ans;
		inorder(root, ans);
		return ans;

	}
	/*
	例子
		4
	   / \
	  2   6
	 / \  / \
	1  3 5   7
	中序遍历的结果应该是：[1, 2, 3, 4, 5, 6, 7]

	以二叉树 [1, null, 2, 3] 为例来演示该代码的执行过程
	1. 初始化：
	res = []
	stk = []

	2. 第一次进入外部 while 循环：
	root = 1，进入内层 while 循环，root 不为空：
	压入栈：stk = [1]
	移动到左子树：root = nullptr（左子树为空）

	3. 出栈并访问节点 1：
	root = 1，弹出栈顶，res = [1]
	root = 1 的右子树是 2，更新 root = 2

	4. 进入内层 while 循环，遍历节点 2 的左子树：
	root = 2，进入内层 while 循环：
	压入栈：stk = [2]
	移动到左子树：root = 3

	5. 进入内层 while 循环，遍历节点 3：
	root = 3，进入内层 while 循环：
	压入栈：stk = [2, 3]
	移动到左子树：root = nullptr（左子树为空）

	6. 出栈并访问节点 3：
	root = 3，弹出栈顶，res = [1, 3]
	root = 3 的右子树为空，更新 root = nullptr

	7. 出栈并访问节点 2：
	root = 2，弹出栈顶，res = [1, 3, 2]
	root = 2 的右子树为空，更新 root = nullptr

	8. 外部 while 循环结束，遍历完成，res = [1, 3, 2]
	*/


	//二叉树的最大深度 - 104
	/*
	给定一个二叉树 root ，返回其最大深度。
	二叉树的 最大深度 是指从根节点到最远叶子节点的最长路径上的节点数。

	示例 1：
	输入：root = [3,9,20,null,null,15,7]
	输出：3

	示例 2：
	输入：root = [1,null,2]
	输出：2
	*/
	int maxDepth(TreeNode* root) 
	{
		if (!root) return 0;
		int maxLeft = maxDepth(root->left) + 1;
		int maxRight = maxDepth(root->right) + 1;
		return max(maxLeft, maxRight);
	}


	//翻转二叉树 - 226
	/*
	给你一棵二叉树的根节点 root ，翻转这棵二叉树，并返回其根节点。
	示例 1：
	输入：root = [4,2,7,1,3,6,9]
	输出：[4,7,2,9,6,3,1]

	示例 2：
	输入：root = [2,1,3]
	输出：[2,3,1]

	示例 3：
	输入：root = []
	输出：[]
	*/
	TreeNode* invertTree(TreeNode* root) 
	{
		if (root == nullptr)
		{
			return nullptr;
		}
		//递归
		TreeNode* left = invertTree(root->left);
		TreeNode* right = invertTree(root->right);
		root->left = right;
		root->right = left;
		return root;
	}
	/*
	假设我们有一个二叉树如下：
			1
		   / \
		  2   3
		 / \
		4   5
	执行过程
	根节点 1：
	左子树是 2，右子树是 3。
	递归翻转左子树：invertTree(2)。
	递归翻转右子树：invertTree(3)。
	左子树 2：
	左子树是 4，右子树是 5。
	递归翻转左子树：invertTree(4)（左子树为 nullptr，返回 nullptr）。
	递归翻转右子树：invertTree(5)（右子树为 nullptr，返回 nullptr）。
	交换左右子树，2 的左子树变成 5，右子树变成 4。
	右子树 3：
	右子树没有子节点，直接返回。
	回到根节点 1：
	交换左右子树，左子树变成 3，右子树变成 2。
	最终翻转后的二叉树如下：

			1
		   / \
		  3   2
			 / \
			5   4
	*/
	//
	bool check(TreeNode* p, TreeNode* q)
	{
		//如果两个节点都为空（nullptr），说明当前这两个节点是对称的，因为两个空节点对称。
		if (!p && !q)
		{
			return true;
		}
		//如果一个节点为空而另一个节点不为空，说明这两部分不对称，
		if (!p || !q)
		{
			return false;
		}
		//如果两个节点都不为空，则：
			//首先比较这两个节点的值 p->val == q->val，如果值不相等，则返回 false，因为对应节点的值必须相等。
			//然后递归地检查：
			//check(p->left, q->right)：检查 p 的左子树是否和 q 的右子树镜像对称。
			//check(p->right, q->left)：检查 p 的右子树是否和 q 的左子树镜像对称。
			//只有当节点的值相等并且左右子树都对称时，才返回 true。
		return p->val == q->val && check(p->left, q->right) && check(p->right, q->left);
	}
	bool isSymmetric(TreeNode* root) 
	{
		return check(root->left, root->right);
	}


	//二叉树的直径 - 543
	/*
	给你一棵二叉树的根节点，返回该树的 直径 。
	二叉树的 直径 是指树中任意两个节点之间最长路径的 长度 。这条路径可能经过也可能不经过根节点 root 。
	两节点之间路径的 长度 由它们之间边数表示。

	示例 1：
	输入：root = [1,2,3,4,5]
	输出：3
	解释：3 ，取路径 [4,2,1,3] 或 [5,2,1,3] 的长度。

	示例 2：
	输入：root = [1,2]
	输出：1
	*/
	int ans = 0;
	int depth(TreeNode* rt)
	{
		if (rt == nullptr)
		{
			return 0;// 访问到空节点了，返回0
		}
		//递归!
		int L = depth(rt->left);// 计算左子树的深度
		int R = depth(rt->right);// 计算右子树的深度
		ans = max(ans, L + R); // 更新当前的最大直径
		return max(L, R) + 1;// 返回该节点为根的子树的深度（因为当前节点本身也要算入深度）
	}

	int diameterOfBinaryTree(TreeNode* root) 
	{
		depth(root);// 调用 depth 函数计算直径
		return ans;// 由于直径计算的是节点数，返回时需要减1
	}
	/*
	假设有如下二叉树：
		1
	   / \
	  2   3
	 / \
	4   5
	我们计算该树的直径：

	从根节点 1 开始:

	左子树是 2，右子树是 3，分别递归计算其深度。
	递归计算左子树的深度:

	对于节点 2：

	左子树是 4，右子树是 5，分别递归计算其深度。
	对于节点 4，它没有子节点，因此 depth(4) 返回 0（左子树深度），depth(4) 返回 0（右子树深度），返回深度 max(0, 0) + 1 = 1。

	对于节点 5，类似地，返回深度 1。

	对于节点 2，左子树深度 Left = 1，右子树深度 Right = 1，当前节点的最大直径为 Left + Right = 1 + 1 = 2。更新 maxd 为 2，然后返回节点 2 的深度 max(1, 1) + 1 = 2。

	递归计算右子树的深度:

	对于节点 3，它没有子节点，因此返回深度 1。
	计算根节点 1 的直径:

	左子树深度 Left = 2，右子树深度 Right = 1，当前节点的最大直径为 Left + Right = 2 + 1 = 3。更新 maxd 为 3。
	最终结果:

	maxd 的值为 3，表示树的直径为 3。因为 maxd 记录的是节点数，路径长度是节点数减 1，所以返回 maxd = 3。
	*/


	//二叉树的层序遍历
	/*
	给你二叉树的根节点 root ，返回其节点值的 层序遍历 。 （即逐层地，从左到右访问所有节点）。
	示例 1：
	输入：root = [3,9,20,null,null,15,7]
	输出：[[3],[9,20],[15,7]]

	示例 2：
	输入：root = [1]
	输出：[[1]]

	示例 3：
	输入：root = []
	输出：[]
	*/
	vector<vector<int>> levelOrder(TreeNode* root) 
	{
		// 存储最终结果，二维数组
		vector<vector<int>> ans;
		if (!root) return ans;
		queue<TreeNode*> q;
		q.push(root);
		
		//使用 队列 实现层序遍历
		while (!q.empty())
		{
			int n = q.size();// 获取当前层节点的数量
			vector<int> cur;// 为当前层创建一个新的 vector
			ans.emplace_back(cur);
			for (int i = 1; i <= n; i++)
			{
				// 获取队列的第一个元素并出队
				TreeNode* node = q.front();
				q.pop();
				// 把当前节点的值放入当前层的 vector 中
				ans.back().emplace_back(node->val);
				// 如果左子树存在，入队
				if (node->left)
				{
					q.push(node->left);
				}
				// 如果右子树存在，入队
				if (node->right)
				{
					q.push(node->right);
				}
			}
		}
		return ans;
	}
	/*
	举例说明
	假设二叉树如下：

			 1
			/ \
		   2   3
		  / \   \
		 4   5   6
	层序遍历的步骤如下：

	初始时，队列中只包含根节点：q = {1}。

	第一层（只有根节点 1）：

	队列的大小是 1，出队节点 1，将其值添加到 ret。
	队列：q = {2, 3}。
	当前层结果：ret = {{1}}。
	第二层（节点 2 和 3）：

	队列的大小是 2，依次出队节点 2 和节点 3，将它们的值添加到 ret。
	队列：q = {4, 5, 6}。
	当前层结果：ret = {{1}, {2, 3}}。
	第三层（节点 4、5 和 6）：

	队列的大小是 3，依次出队节点 4、5 和 6，将它们的值添加到 ret。
	队列：q = {}（空队列）。
	当前层结果：ret = {{1}, {2, 3}, {4, 5, 6}}。
	返回结果：最终的层序遍历结果是 ret = {{1}, {2, 3}, {4, 5, 6}}。

	*/

	//将有序数组转化为二叉搜索树 - 108
	/*
	给你一个整数数组 nums ，其中元素已经按 升序 排列，请你将其转换为一棵平衡二叉搜索树。
	示例 1：
	输入：nums = [-10,-3,0,5,9]
	输出：[0,-3,9,-10,null,5]
	解释：[0,-10,5,null,-3,null,9] 也将被视为正确答案：

	示例 2：
	输入：nums = [1,3]
	输出：[3,1]
	解释：[1,null,3] 和 [3,1] 都是高度平衡二叉搜索树。
	*/
	TreeNode* helper(vector<int>& nums,int left,int right)
	{
		if (left > right)
		{
			return nullptr;
		}
		int mid = (left + right) / 2;

		TreeNode* root = new TreeNode(nums[mid]);
		root->left = helper(nums, left, mid - 1);
		root->right = helper(nums, mid + 1, right);
		return root;
	}
	//中序遍历，总是选择中间位置左边的数字作为根节点
	TreeNode* sortedArrayToBST(vector<int>& nums) 
	{
		return helper(nums, 0, nums.size() - 1);
	}
	/*
	递归过程解析
	假设输入数组 nums = [-10, -3, 0, 5, 9]，我们逐步看递归是如何构建二叉搜索树的。

	初始调用：sortedArrayToBST(nums)
	helper(nums, 0, 4)：当前区间为 [0, 4]，中间元素 nums[2] = 0，因此根节点是 0。
	构建左子树：helper(nums, 0, 1)
	helper(nums, 0, 1)：当前区间为 [0, 1]，中间元素 nums[0] = -10，因此左子树的根是 -10。
	构建左子树：helper(nums, 0, -1)，返回 nullptr，表示没有左子节点。
	构建右子树：helper(nums, 1, 1)，当前区间为 [1, 1]，中间元素 nums[1] = -3，因此右子树的根是 -3。
	构建左子树：helper(nums, 1, 0)，返回 nullptr，表示没有左子节点。
	构建右子树：helper(nums, 2, 1)，返回 nullptr，表示没有右子节点。
	构建右子树：helper(nums, 3, 4)
	helper(nums, 3, 4)：当前区间为 [3, 4]，中间元素 nums[3] = 5，因此右子树的根是 5。
	构建左子树：helper(nums, 3, 2)，返回 nullptr，表示没有左子节点。
	构建右子树：helper(nums, 4, 4)，当前区间为 [4, 4]，中间元素 nums[4] = 9，因此右子树的根是 9。
	构建左子树：helper(nums, 4, 3)，返回 nullptr，表示没有左子节点。
	构建右子树：helper(nums, 5, 4)，返回 nullptr，表示没有右子节点。
	最终生成的二叉搜索树
        0
       / \
     -10   5
       \    \
      -3     9
	*/


	//验证二叉搜索树 - 98
	/*
	给你一个二叉树的根节点 root ，判断其是否是一个有效的二叉搜索树。
	有效二叉搜索树定义如下：

	节点的左子树只包含 小于 当前节点的数。
	节点的右子树只包含 大于 当前节点的数。
	所有左子树和右子树自身必须也是二叉搜索树。
	示例 1：
	输入：root = [2,1,3]
	输出：true

	示例 2：
	输入：root = [5,1,4,null,null,3,6]
	输出：false
	解释：根节点的值是 5 ，但是右子节点的值是 4 。
	*/

	/*
	注：BST，Binary Search Tree
	断一棵树是否是二叉搜索树的标准是：
	对于树中的每个节点，左子树的所有节点值都必须小于该节点的值；
	右子树的所有节点值都必须大于该节点的值；
	这些条件对于每一个节点的左右子树都必须递归满足。
	*/
	//递归
	bool helper2(TreeNode* root, long long lower, long long upper)
	{
		if (root == nullptr)
		{
			return true;
		}
		if (root->val <= lower || root->val >= upper)
		{
			return false;
		}
		return helper2(root->left, lower, root->val) && helper2(root->right, root->val, upper);
	}
	bool isValidBST(TreeNode* root) 
	{
		return helper2(root, LONG_MIN, LONG_MAX);
	}

	//方法二：中序遍历结果为升序
	//bool isValidBST(TreeNode* root) {
	//	stack<TreeNode*> stack;
	//	long long inorder = (long long)INT_MIN - 1;

	//	while (!stack.empty() || root != nullptr) {
	//		while (root != nullptr) {
	//			stack.push(root);
	//			root = root->left;
	//		}
	//		root = stack.top();
	//		stack.pop();
	//		// 如果中序遍历得到的节点的值小于等于前一个 inorder，说明不是二叉搜索树
	//		if (root->val <= inorder) {
	//			return false;
	//		}
	//		inorder = root->val;
	//		root = root->right;
	//	}
	//	return true;
	//}

	//二叉搜索树中第K小的元素 - 230
	/*
	给定一个二叉搜索树的根节点 root ，和一个整数 k ，请你设计一个算法查找其中第 k 小的元素（从 1 开始计数）。
	示例 1：
	输入：root = [3,1,4,null,2], k = 1
	输出：1

	示例 2：
	输入：root = [5,3,6,2,4,null,null,1], k = 3
	输出：3
	*/

	int kthSmallest(TreeNode* root, int k) 
	{
		stack<TreeNode*> stack;
		while (root != nullptr || stack.size()>0)
		{
			//1，先向左子树深入，直到最左边的节点
			while (root!=nullptr)
			{
				stack.push(root);
				root = root->left;
			}

			//2，处理栈顶元素
			root = stack.top();//获取栈顶元素
			stack.pop();//弹出栈顶元素

			--k;// 找到一个元素，k减1
			if (k == 0)// 如果k已经为0，说明当前节点就是我们要找的第k小元素
			{
				break;
			}
			//3，移动右子树
			root = root->right;
		}
		// 返回当前节点的值，说明它是第k小的元素
		return root->val;
	}
	/*
	示例
	假设我们有一棵二叉搜索树：

		   5
		  / \
		 3   7
		/ \  / \
	   2  4 6  8
	要求找出第 3 小的元素。

	中序遍历顺序：2, 3, 4, 5, 6, 7, 8
	第 3 小元素是 4。
	执行步骤：

	初始化栈为空，当前节点为 5。
	进入内层循环，将 5 的左子树压入栈：5 -> 3 -> 2。
	弹出 2，访问它，k--，此时 k = 2。
	弹出 3，访问它，k--，此时 k = 1。
	弹出 4，访问它，k--，此时 k = 0。此时已经找到第 3 小的元素，返回 4。
	*/


	//二叉树的右视图 - 199
	/*
	给定一个二叉树的 根节点 root，想象自己站在它的右侧，按照从顶部到底部的顺序，返回从右侧所能看到的节点值。
	示例 1:
	输入: [1,2,3,null,5,null,4]
	输出: [1,3,4]

	示例 2:
	输入: [1,null,3]
	输出: [1,3]

	示例 3:
	输入: []
	输出: []
	 */
	vector<int> rightSideView(TreeNode* root) 
	{
		unordered_map<int, int> mp; // 记录每一层最右边的节点
		int max_depth = -1;// 记录树的最大深度

		queue<TreeNode*> nodeQueue;// 队列，用于存储当前层的节点
		queue<int> depthQueue;//队列，用于储存当前节点对应的深度
		nodeQueue.push(root);
		depthQueue.push(0);

		while (!nodeQueue.empty())
		{
			TreeNode* node = nodeQueue.front(); // 获取当前队列中的节点
			nodeQueue.pop();  // 弹出该节点

			int depth = depthQueue.front();// 获取当前节点的深度
			depthQueue.pop();// 弹出该深度

			// 如果当前节点不为空
			if (node != nullptr)
			{
				//更新最大深度
				max_depth = max(max_depth, depth);
				//更新当前深度的最右面节点的值 - 这一步是关键：不断向右更新
				mp[depth] = node->val;
				//将当前节点的左右子节点入队，并将深度+1
				nodeQueue.push(node->left);
				nodeQueue.push(node->right);
				depthQueue.push(depth + 1);
				depthQueue.push(depth + 1);
			}
		}
		//生成最终的右视图
		vector<int> ans;
		for (int i = 0; i <= max_depth; i++)
		{
			ans.emplace_back (mp[i]);
		}
		return ans;
	}

	/*
	我们以以下这棵树为例：
		   1
		 /   \
		2     3
	   / \   / \
	  4   5 6   7
			   / \
			  8   9
	初始状态：

	nodeQueue: [1]
	depthQueue: [0]
	rightmostValueAtDepth: {}
	第一层（depth = 0）：

	队列中的节点是 1，深度是 0。
	更新 rightmostValueAtDepth[0] = 1。
	将节点 1 的左右子节点 2 和 3 加入队列，深度分别为 1。
	第二层（depth = 1）：

	队列中的节点是 2 和 3，深度是 1。
	更新 rightmostValueAtDepth[1] = 3（节点 3 是当前层最右边的节点）。
	将节点 2 和 3 的左右子节点加入队列，深度为 2。
	第三层（depth = 2）：

	队列中的节点是 4, 5, 6, 7，深度是 2。
	更新 rightmostValueAtDepth[2] = 7（节点 7 是当前层最右边的节点）。
	将节点 6 和 7 的左右子节点加入队列，深度为 3。
	第四层（depth = 3）：

	队列中的节点是 8 和 9，深度是 3。
	更新 rightmostValueAtDepth[3] = 9（节点 9 是当前层最右边的节点）。
	最终输出：

	rightmostValueAtDepth: {0: 1, 1: 3, 2: 7, 3: 9}
	rightView: [1, 3, 7, 9]
	因此，右视图是 [1, 3, 7, 9]。
	*/


	//二叉树展开为链表 - 114
	/*
	给你二叉树的根结点 root ，请你将它展开为一个单链表：
	展开后的单链表应该同样使用 TreeNode ，其中 right 子指针指向链表中下一个结点，而左子指针始终为 null 。
	展开后的单链表应该与二叉树 先序遍历 顺序相同。

	示例 1：
	输入：root = [1,2,5,3,4,null,6]
	输出：[1,null,2,null,3,null,4,null,5,null,6]

	示例 2：
	输入：root = []
	输出：[]

	示例 3：
	输入：root = [0]
	输出：[0]
	*/
	//递归函数，用于执行前序遍历
	void preorder(TreeNode* root, vector<TreeNode*>& ans)
	{
		if (!root) return;
		ans.emplace_back(root);
		preorder(root->left, ans);
		preorder(root->right, ans);
	}

	void flatten(TreeNode* root) 
	{
		vector<TreeNode*> ans;
		preorder(root, ans);
		int n = ans.size();
		//遍历得到的节点列表 l，对于每一对相邻节点，将前一个节点的 left 指针置为 nullptr，
		//并将其 right 指针指向下一个节点。这样就实现了将树的结构转换为链表。
		for (int i = 1; i < n; i++)
		{
			TreeNode* prev = ans[i - 1];
			TreeNode* curr = ans[i];
			prev->left = nullptr;
			prev->right = curr;
		}
	}

	/*
	举例说明
	假设输入的二叉树是：
		 1
		/ \
	   2   5
	  / \   \
	 3   4   6
	第一步：前序遍历
	通过 preorderTraversal 函数遍历该树，结果将会是一个节点序列：[1, 2, 3, 4, 5, 6]。

	第二步：重建链表
	接下来，在 flatten 方法中，依次处理节点序列，重建链表的结构：

	l[0] 对应节点 1，l[1] 对应节点 2，l[2] 对应节点 3，l[3] 对应节点 4，l[4] 对应节点 5，l[5] 对应节点 6。
	将节点的 left 设置为 nullptr，并将 right 指向下一个节点：
	1->right = 2
	2->right = 3
	3->right = 4
	4->right = 5
	5->right = 6
	最终树的结构变为一个链表：

	rust
	复制代码
	1 -> 2 -> 3 -> 4 -> 5 -> 6
	*/


	//从前序与中序遍历序列构造二叉树 - 105
	/*
	给定两个整数数组 preorder 和 inorder ，其中 preorder 是二叉树的先序遍历， inorder 是同一棵树的中序遍历，请构造二叉树并返回其根节点。
	示例 1:
	输入: preorder = [3,9,20,15,7], inorder = [9,3,15,20,7]
	输出: [3,9,20,null,null,15,7]
	
	示例 2:
	输入: preorder = [-1], inorder = [-1]
	输出: [-1]
	*/
	unordered_map<int, int> index;
	//preorder：前序遍历序列。 inorder：中序遍历序列。preorder_left 和 preorder_right：当前递归中前序遍历的左右边界。 inorder_left 和 inorder_right：当前递归中中序遍历的左右边界。
	TreeNode* myBuildTree(const vector<int>& preorder, const vector<int>& inorder,
		int preorder_left, int preorder_right, int inorder_left, int inorder_right)
	{
		if (preorder_left > preorder_right)
		{
			return nullptr;
		}
		// 前序遍历中的第一个节点就是根节点
		int preorder_root = preorder_left;
		// 在中序遍历中定位根节点
		int inorder_root = index[preorder[preorder_root]];
		//先把根节点建立出来
		TreeNode* root = new TreeNode(preorder[preorder_root]);
		// 得到左子树中的节点数目
		int size_left_subtree = inorder_root - inorder_left;
		//递归地构造左子树，并连接到根节点
		root->left = myBuildTree(preorder, inorder, preorder_left + 1, preorder_left + size_left_subtree, inorder_left, inorder_root - 1);
		//递归地构造右子树，并连接到根节点
		root->right = myBuildTree(preorder, inorder, preorder_left + size_left_subtree + 1, preorder_right, inorder_root + 1, inorder_right);

		return root;
	}

	TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) 
	{
		int n = preorder.size();
		//构造哈希映射，希望我们快速定位根节点
		for (int i = 0; i < n; i++)
		{
			index[inorder[i]] = i;
		}

		return myBuildTree(preorder, inorder, 0, n - 1, 0, n - 1);
	}
	/*
	示例见Notion
	*/
	

	//路径总和Ⅲ - 437
	/*
	给定一个二叉树的根节点 root ，和一个整数 targetSum ，求该二叉树里节点值之和等于 targetSum 的 路径 的数目。
	路径 不需要从根节点开始，也不需要在叶子节点结束，但是路径方向必须是向下的（只能从父节点到子节点）。

	示例 1：
	输入：root = [10,5,-3,3,2,null,11,3,-2,null,1], targetSum = 8
	输出：3
	解释：和等于 8 的路径有 3 条，如图所示。

	示例 2：
	输入：root = [5,4,8,11,null,13,4,7,2,null,null,5,1], targetSum = 22
	输出：3
	*/
	//思路 前缀和：键是从根节点到某个节点的路径和，值是该路径和出现的次数。
	unordered_map<long long, int> mp;
	//深度优先搜索函数  - root：当前节点。curr：从根节点到当前节点路径的和。targetSum：目标路径和。
	int dfs(TreeNode* root, long long presum, int targetSum)
	{
		if (!root) return 0;
		int ans = 0;
		presum += root->val;
		if (mp.count(presum - targetSum))
		{
			ans = mp[presum - targetSum];
		}
		
		mp[presum]++; // 增加当前路径和的计数
		ans += dfs(root->left, presum, targetSum);// 遍历左子树
		ans += dfs(root->right, presum, targetSum);// 遍历右子树
		mp[presum]--;//，回溯并清理当前路径和的计数，以避免影响其他分支的计算

		return ans;
	}

	int pathSum(TreeNode* root, int targetSum) 
	{
		mp[0] = 1;
		return dfs(root, 0, targetSum);
	}
	/*
	示例见Notion
	*/


	//二叉树的最近公共祖先 - 236
	/*
	给定一个二叉树, 找到该树中两个指定节点的最近公共祖先。
	百度百科中最近公共祖先的定义为：“对于有根树 T 的两个节点 p、q，最近公共祖先表示为一个节点 x，
	满足 x 是 p、q 的祖先且 x 的深度尽可能大（一个节点也可以是它自己的祖先）。”

	示例 1：
	输入：root = [3,5,1,6,2,0,8,null,null,7,4], p = 5, q = 1
	输出：3
	解释：节点 5 和节点 1 的最近公共祖先是节点 3 。

	示例 2：
	输入：root = [3,5,1,6,2,0,8,null,null,7,4], p = 5, q = 4
	输出：5
	解释：节点 5 和节点 4 的最近公共祖先是节点 5 。因为根据定义最近公共祖先节点可以为节点本身。

	示例 3：
	输入：root = [1,2], p = 1, q = 2
	输出：1
	*/

	TreeNode* ans2;
	//布尔值 true 或 false，表示当前子树中是否包含p或q
	bool dfs(TreeNode* root, TreeNode* p, TreeNode* q)
	{
		if (root == nullptr) return false;
		bool lson = dfs(root->left, p, q);
		bool rson = dfs(root->right, p, q);
		//第一种情况：lson && rson
		//如果当前节点的左右子树各包含一个目标节点（p 和q），说明当前节点是最近公共祖先，因为p 和q 分布在其两侧。
		//第二种情况：((root->val == p->val || root->val == q->val) && (lson || rson))
		//如果当前节点的值等于p 或q 的值，并且其左子树或右子树中包含另一个目标节点，则当前节点也是最近公共祖先。
		if ((lson && rson) || ((root->val == p->val || root->val == q->val) && (lson || rson)))
		{
			ans2 = root;
		}
		return lson || rson || (root->val == p->val || root->val == q->val);
	}
	TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q)
	{
		dfs(root, p, q);
		return ans2;
	}
	/*
	示例见Notion
	*/


	//二叉树中的最大路径和 - 124
	/*
	二叉树中的 路径 被定义为一条节点序列，序列中每对相邻节点之间都存在一条边。同一个节点在一条路径序列中 至多出现一次 。
	该路径 至少包含一个 节点，且不一定经过根节点。路径和 是路径中各节点值的总和。
	给你一个二叉树的根节点 root ，返回其 最大路径和 。

	示例 1：
	输入：root = [1,2,3]
	输出：6
	解释：最优路径是 2 -> 1 -> 3 ，路径和为 2 + 1 + 3 = 6

	示例 2：
	输入：root = [-10,9,20,null,null,15,7]
	输出：42
	解释：最优路径是 15 -> 20 -> 7 ，路径和为 15 + 20 + 7 = 42
	*/

	int ans = INT_MIN;
	int maxGain(TreeNode* root)
	{
		if (!root) return 0;

		//递归计算左右子节点的最大贡献值
		//只有在最大贡献值大于0时，才会选取对应子节点
		int leftMax = max(maxGain(root->left), 0);
		int rightMax = max(maxGain(root->right), 0);

		//节点的最大路径和 取决于 该节点的值 与 该节点的左右子节点的最大贡献值
		int curMax = root->val + leftMax + rightMax;

		//更新答案
		ans = max(ans, curMax);

		//返回节点的最大贡献值
		return root->val + max(leftMax, rightMax);
	}
	int maxPathSum(TreeNode* root)
	{
		maxGain(root);
		return ans;
	}
	/*
	示例见Notion
	*/
};


////*******************************************     图论     ********************************************////
class Solution_Pic 
{
public:

	//岛屿数量 - 200
	/*
	给你一个由 '1'（陆地）和 '0'（水）组成的的二维网格，请你计算网格中岛屿的数量。
	岛屿总是被水包围，并且每座岛屿只能由水平方向和/或竖直方向上相邻的陆地连接形成。
	此外，你可以假设该网格的四条边均被水包围。
	示例 1：
	输入：grid = [
	  ["1","1","1","1","0"],
	  ["1","1","0","1","0"],
	  ["1","1","0","0","0"],
	  ["0","0","0","0","0"]
	]
	输出：1

	示例 2：
	输入：grid = [
	  ["1","1","0","0","0"],
	  ["1","1","0","0","0"],
	  ["0","0","1","0","0"],
	  ["0","0","0","1","1"]
	]
	输出：3
	*/
	//grid：网格数组，表示岛屿的布局。 r 和 c：当前正在访问的网格位置。
	void dfs(vector<vector<char>>& grid, int row, int col)
	{
		int m = grid.size();
		int n = grid[0].size();

		//将当前访问的位置 (r, c) 标记为 '0'，表示已经访问过
		grid[row][col] = '0';
		//然后检查当前格子的四个相邻格子（上下左右）
		int dx[4] = { 0,0,1,-1 };
		int dy[4] = { 1,-1,0,0 };
		for (int i = 0; i < 4; i++)
		{
			int newx = row + dx[i];
			int newy = col + dy[i];
			if (newx >= 0 && newx < m && newy >= 0 && newy < n && grid[newx][newy] == '1')
			{
				dfs(grid, newx, newy);
			}
		}
		//如果当前位置的值为 '0' 或者超出了网格的边界，则不进行任何操作。
		//每次递归会访问与当前 '1' 相邻的所有 '1'，直到整个岛屿的所有部分都被标记为 '0'。
		//这样确保在岛屿的一个区域被标记为 '0' 后，不会被重复计数。
	}

	int numIslands(vector<vector<char>>& grid)
	{
		int m = grid.size();
		int n = grid[0].size();
		int ans = 0;
		for (int row = 0; row < m; row++)
		{
			for (int col = 0; col < n; col++)
			{
				if (grid[row][col] == '1')
				{
					ans++;
					dfs(grid, row, col);
				}
			}
		}
		return ans;
	}
	/*
	示例见Notion
	*/


	//腐烂的橘子 - 994
	/*
	在给定的 m x n 网格 grid 中，每个单元格可以有以下三个值之一：
	值 0 代表空单元格；
	值 1 代表新鲜橘子；
	值 2 代表腐烂的橘子。
	每分钟，腐烂的橘子 周围 4 个方向上相邻 的新鲜橘子都会腐烂。
	返回 直到单元格中没有新鲜橘子为止所必须经过的最小分钟数。如果不可能，返回 -1 。

	示例 1：
	输入：grid = [[2,1,1],[1,1,0],[0,1,1]]
	输出：4

	示例 2：
	输入：grid = [[2,1,1],[0,1,1],[1,0,1]]
	输出：-1
	解释：左下角的橘子（第 2 行， 第 0 列）永远不会腐烂，因为腐烂只会发生在 4 个方向上。

	示例 3：
	输入：grid = [[0,2]]
	输出：0
	解释：因为 0 分钟时已经没有新鲜橘子了，所以答案就是 0 。
	*/

	int orangesRotting(vector<vector<int>>& grid) 
	{
		int m = grid.size();
		int n = grid[0].size();
		int cnt = 0;  // 记录新鲜橘子的数量
		int ans = 0;  // 记录腐烂所需的分钟数
		queue<pair<int, int>> q;  // 队列，用于保存腐烂橘子的坐标
		int dx[4] = { 0, 1, 0, -1 };  // 右、下、左、上的方向
		int dy[4] = { 1, 0, -1, 0 };

		// 第一次遍历，初始化腐烂橘子的队列和计算新鲜橘子的数量
		for (int i = 0; i < m; ++i)
		{
			for (int j = 0; j < n; ++j)
			{
				if (grid[i][j] == 1)
				{
					cnt++;  // 统计新鲜橘子的数量
				}
				else if (grid[i][j] == 2)
				{
					q.push({ i, j });  // 将腐烂橘子的坐标加入队列
				}
			}
		}

		// BFS开始
		while (!q.empty() && cnt > 0)
		{
			int size = q.size();
			for (int i = 0; i < size; ++i)
			{
				int x = q.front().first;
				int y = q.front().second;
				q.pop();
				// 检查四个方向的邻居
				for (int d = 0; d < 4; ++d)
				{
					int nx = x + dx[d];
					int ny = y + dy[d];
					if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == 1)
					{
						grid[nx][ny] = 2;  // 使新鲜橘子变成腐烂橘子
						cnt--;  // 新鲜橘子数减一
						q.push({ nx, ny });  // 将新腐烂的橘子加入队列
					}
				}
			}
			ans++;  // 每次外层循环结束表示腐烂一步完成，时间+1
		}

		// 如果还剩下新鲜橘子，返回 -1，否则返回腐烂的时间
		return cnt > 0 ? -1 : ans;
	}


	//课程表 - 207
	/*
	你这个学期必须选修 numCourses 门课程，记为 0 到 numCourses - 1 。
	在选修某些课程之前需要一些先修课程。 先修课程按数组 prerequisites 给出，
	其中 prerequisites[i] = [ai, bi] ，表示如果要学习课程 ai 则 必须 先学习课程  bi 。
	例如，先修课程对 [0, 1] 表示：想要学习课程 0 ，你需要先完成课程 1 。
	请你判断是否可能完成所有课程的学习？如果可以，返回 true ；否则，返回 false 。

	示例 1：
	输入：numCourses = 2, prerequisites = [[1,0]]
	输出：true
	解释：总共有 2 门课程。学习课程 1 之前，你需要完成课程 0 。这是可能的。

	示例 2：
	输入：numCourses = 2, prerequisites = [[1,0],[0,1]]
	输出：false
	解释：总共有 2 门课程。学习课程 1 之前，你需要先完成​课程 0 ；并且学习课程 0 之前，你还应先完成课程 1 。
	这是不可能的。
	*/
	//思路：判断有向图中是否存在环

	//edges 是一个二维向量，用于存储图的邻接表。edges[u] 存储的是课程 u 的所有后置课程。
	//比如，如果课程 0 需要课程 1，则 edges[1].push_back(0)。
	vector<vector<int>>edges;// 记录图中的边，edges[u]表示课程u的所有后继课程
	vector<int> visited;// 记录每个节点的访问状态，0表示未访问，1表示正在访问，2表示已访问
	bool ans = true;// 标志变量，用于检测图中是否有环
	void dfs_class(int u)
	{
		visited[u] = 1;// 设置当前节点正在访问中
		 // 遍历所有u的后继节点v
		for (int v : edges[u])
		{
			if (visited[v] == 0)
			{
				dfs_class(v);
				// 如果在递归中发现环，则返回
				if (!ans) return;
			}
			// 如果v正在访问，说明存在环
			else if (visited[v] == 1)
			{
				ans = false;
				return;
			}
		}
		visited[u] = 2;  // 当前节点处理完毕，标记为已访问
	}

	bool canFinish(int numCourses, vector<vector<int>>& prerequisites) 
	{
		edges.resize(numCourses);// 初始化图的大小
		visited.resize(numCourses);// 初始化访问状态
		// 填充图的邻接表
		for (const auto& info : prerequisites)
		{
			edges[info[1]].push_back(info[0]);
		}
		// 遍历所有课程，进行DFS
		for (int i = 0; i < numCourses && ans; i++)
		{
			if (!visited[i])
			{
				dfs_class(i);// 对每个未访问的课程进行DFS遍历
			}
		}
		return ans;  // 如果valid为true，表示没有环，所有课程可以完成
	}


	//实现Trie（前缀树） - 208
	/*
	Trie（发音类似 "try"）或者说 前缀树 是一种树形数据结构，用于高效地存储和检索字符串数据集中的键。
	这一数据结构有相当多的应用情景，例如自动补全和拼写检查。
	请你实现 Trie 类：

	Trie() 初始化前缀树对象。
	void insert(String word) 向前缀树中插入字符串 word 。
	boolean search(String word) 如果字符串 word 在前缀树中，返回 true（即，在检索之前已经插入）；否则，返回 false 。
	boolean startsWith(String prefix) 如果之前已经插入的字符串 word 的前缀之一为 prefix ，返回 true ；否则，返回 false 。
	示例：

	输入
	["Trie", "insert", "search", "search", "startsWith", "insert", "search"]
	[[], ["apple"], ["apple"], ["app"], ["app"], ["app"], ["app"]]
	输出
	[null, null, true, false, true, null, true]

	解释
	Trie trie = new Trie();
	trie.insert("apple");
	trie.search("apple");   // 返回 True
	trie.search("app");     // 返回 False
	trie.startsWith("app"); // 返回 True
	trie.insert("app");
	trie.search("app");     // 返回 True
	*/
	class Trie 
	{
	private:
		vector<Trie*> children;
		//标记当前节点是否是一个单词的结束节点。
		//如果 isEnd 为 true，意味着从根节点到当前节点所表示的字符串是一个完整的单词；
		//如果 isEnd 为 false，则表示当前节点仅为某个单词的前缀，而不是完整的单词。
		bool isEnd;
		//这个辅助函数用于查找一个前缀是否在当前 Trie 树中存在。prefix 是我们要查找的前缀字符串。
		Trie* searchPrefix(string prefix)
		{
			Trie* node = this;
			for (char ch : prefix)
			{
				ch -= 'a';// 转换字符为 0 到 25 的索引
				if (node->children[ch] == nullptr)
				{
					return nullptr;
				}
				node = node->children[ch];
			}
			return node;
		}


	public:
		Trie():children(26),isEnd(false)
		{
			//构造函数
		}
		/*
		insert 函数用于将一个单词插入到 Trie 树中。
		这个操作会按照单词的字符逐个向下查找节点，如果某个字符对应的子节点不存在，就会创建一个新的节点。
		遍历完所有字符后，node->isEnd = true 表示这个节点是一个完整单词的结束。
		*/
		void insert(string word) 
		{
			Trie* node = this;
			for (char ch : word)
			{
				ch -= 'a';
				if (node->children[ch] == nullptr)
				{
					node->children[ch] = new Trie();// 如果没有子节点，创建新节点
				}
				node = node->children[ch];// 移动到下一个子节点
			}
			node->isEnd = true;
		}
		/*
		search 函数用于检查 Trie 树中是否存在一个完整的单词。
		该函数调用 searchPrefix 来查找单词的前缀。
		如果找到了前缀，并且最后一个节点的 isEnd 为 true，说明该单词存在于树中。
		*/
		bool search(string word) 
		{
			Trie* node = this->searchPrefix(word);// 查找给定单词的前缀
			return node != nullptr && node->isEnd;  // 如果找到该前缀，并且该节点是单词的结束，返回 true
		}
		/*
		startsWith 函数用于检查 Trie 树中是否有任何单词以给定的前缀开始。
		该函数调用 searchPrefix 来查找前缀。
		如果返回值不为 nullptr，表示前缀存在，返回 true。
		*/
		bool startsWith(string prefix) 
		{
			Trie* node = this->searchPrefix(prefix);
			return node != nullptr;// 查找前缀，如果找到则返回 true
		}
	};
};

////*******************************************     回溯     ********************************************////
class Solution_Back 
{
public:
	//全排列 - 46
	/*
	给定一个不含重复数字的数组 nums ，返回其 所有可能的全排列 。你可以 按任意顺序 返回答案。
	示例 1：
	输入：nums = [1,2,3]
	输出：[[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]

	示例 2：
	输入：nums = [0,1]
	输出：[[0,1],[1,0]]

	示例 3：
	输入：nums = [1]
	输出：[[1]]
	*/
	vector<vector<int>> ans;
	void backtrack(vector<int>& output,int first,int len)
	{
		// 所有数都填完了
		if (first == len)
		{
			ans.emplace_back(output);
			return;
		}
		for (int i = first; i < len; i++)
		{
			//动态维护数组
			swap(output[i], output[first]);
			//继续递归填下一个数
			backtrack(output, first + 1, len);
			//撤销操作
			swap(output[i], output[first]);
		}
	}
	vector<vector<int>> permute(vector<int>& nums) 
	{
		backtrack(nums, 0, (int)nums.size());
		return ans;
	}


	//子集 - 78
	/*
	给你一个整数数组 nums ，数组中的元素 互不相同 。返回该数组所有可能的子集（幂集）。
	解集 不能 包含重复的子集。你可以按 任意顺序 返回解集。
	示例 1：
	输入：nums = [1,2,3]
	输出：[[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]

	示例 2：
	输入：nums = [0]
	输出：[[],[0]]
	*/
	vector<int> son;// 用来存储当前递归状态下的子集
	vector<vector<int>> ans; // 用来存储所有的子集结果
	void dfs(int cur, vector<int>& nums)
	{
		if (cur == nums.size())
		{
			ans.push_back(son);
			return;
		}
		son.push_back(nums[cur]); // 选择当前元素
		dfs(cur + 1, nums);// 递归考虑下一元素，选择当前元素
		son.pop_back();// 撤销当前选择
		dfs(cur + 1, nums); // 递归考虑下一元素，不选择当前元素(如果没有这一行，只能生成[1, 2, 3])
	}
	vector<vector<int>> subsets(vector<int>& nums) 
	{
		dfs(0, nums);
		return ans;
	}

	//电话号码的字母组合 - 17
	/*
	给定一个仅包含数字 2-9 的字符串，返回所有它能表示的字母组合。答案可以按 任意顺序 返回。
	给出数字到字母的映射如下（与电话按键相同）。注意 1 不对应任何字母。
	示例 1：
	输入：digits = "23"
	输出：["ad","ae","af","bd","be","bf","cd","ce","cf"]

	示例 2：
	输入：digits = ""
	输出：[]

	示例 3：
	输入：digits = "2"
	输出：["a","b","c"]
	*/


	//回溯:用于递归生成所有的字母组合。
	//它通过逐步选择每个数字对应的字母，来构建可能的组合，并将完整的组合存入 combinations 中。
	void backtrack_phone(vector<string>& ans,const unordered_map<char,string>& phoneMap,
							const string& digits,int index,string& combination)
	{
		if (index == digits.size())
		{
			ans.push_back(combination);
		}
		else
		{
			//获取当前数字对应的字母串
			char digit = digits[index];
			const string& letters = phoneMap.at(digit);
			// 遍历该字母串中的每个字母
			for (const char& letter : letters)
			{
				combination.push_back(letter);
				backtrack_phone(ans, phoneMap, digits, index + 1, combination);
				combination.pop_back();
			}
		}
	}
	vector<string> letterCombinations(string digits) 
	{
		vector<string> ans;
		if (digits.empty())
		{
			return ans;
		}
		// 用 unordered_map 映射数字到对应的字母字符串
		unordered_map<char, string> phoneMap
		{
			{'2',"abc"},
			{'3', "def"},
			{'4', "ghi"},
			{'5', "jkl"},
			{'6', "mno"},
			{'7', "pqrs"},
			{'8', "tuv"},
			{'9', "wxyz"}
		};
		string combination;// 当前正在构建的字母组合
		backtrack_phone(ans, phoneMap, digits, 0, combination);
		return ans;
	}

	//组合总数 - 39
	/*
	给你一个 无重复元素 的整数数组 candidates 和一个目标整数 target ，
	找出 candidates 中可以使数字和为目标数 target 的 所有 不同组合 ，并以列表形式返回。
	你可以按 任意顺序 返回这些组合。
	candidates 中的 同一个 数字可以 无限制重复被选取 。如果至少一个数字的被选数量不同，则两种组合是不同的。
	对于给定的输入，保证和为 target 的不同组合数少于 150 个。

	示例 1：
	输入：candidates = [2,3,6,7], target = 7
	输出：[[2,2,3],[7]]
	解释：
	2 和 3 可以形成一组候选，2 + 2 + 3 = 7 。注意 2 可以使用多次。
	7 也是一个候选， 7 = 7 。
	仅有这两种组合。

	示例 2：
	输入: candidates = [2,3,5], target = 8
	输出: [[2,2,2,2],[2,3,3],[3,5]]

	示例 3：
	输入: candidates = [2], target = 1
	输出: []
	*/
	void backtrack_combinationSum(vector<int>& candidates,int target,vector<vector<int>>& ans,
									vector<int>& combine,int index)
	{
		// 如果已经处理完所有的候选数
		if (index == candidates.size())
		{
			return;
		}
		// 如果剩余目标值为 0，说明当前组合满足条件，将其加入结果集
		if (target == 0)
		{
			ans.emplace_back(combine);// 将当前组合添加到结果中
			return;
		}

		// 直接跳过当前数，递归继续处理下一个数 - 即不以第一个数为起点，每一个数都可以为起点
		backtrack_combinationSum(candidates, target, ans, combine, index + 1);
		// 选择当前数，更新目标值，递归处理
		if (target - candidates[index] >= 0) // 只有当当前数可以使用时才进行选择
		{
			// 选择当前数
			combine.emplace_back(candidates[index]);
			// 递归继续处理（可以重复选择同一个数）
			backtrack_combinationSum(candidates, target - candidates[index], ans, combine, index);
			combine.pop_back();
		}
	}

	vector<vector<int>> combinationSum(vector<int>& candidates, int target) 
	{
		vector<vector<int>> ans;// 用于存储所有符合条件的组合
		vector<int> combine;// 用于存储当前正在构建的组合
		backtrack_combinationSum(candidates, target, ans, combine, 0);
		return ans;
	}

	//括号生成 - 22
	/*
	数字 n 代表生成括号的对数，请你设计一个函数，用于能够生成所有可能的并且 有效的 括号组合。
	示例 1：
	输入：n = 3
	输出：["((()))","(()())","(())()","()(())","()()()"]
	
	示例 2：
	输入：n = 1
	输出：["()"]
	*/
	void backtrack_bracket(vector<string>& ans, string& current, int open, int close, int n)
	{
		//基本条件：如果当前字符串的长度已经是 n * 2（即已经添加了 n 对括号）
		if (current.size() == n * 2)
		{
			ans.push_back(current);// 将当前有效的括号组合添加到结果中
			return;
		}
		// 如果左括号的数量还小于 n，说明可以继续添加左括号
		if (open < n)
		{
			current.push_back('(');
			backtrack_bracket(ans, current, open + 1, close, n);
			current.pop_back();
		}
		// 如果右括号的数量小于左括号的数量，说明可以继续添加右括号
		if (close < open)
		{
			current.push_back(')');
			backtrack_bracket(ans, current, open, close + 1, n);
			current.pop_back();
		}
	}
	vector<string> generateParenthesis(int n) 
	{
		vector<string> ans;
		string current;
		backtrack_bracket(ans, current, 0, 0, n);
		return ans;
	}


	//单词搜索 - 79
	/*
	给定一个 m x n 二维字符网格 board 和一个字符串单词 word 。
	如果 word 存在于网格中，返回 true ；否则，返回 false 。
	单词必须按照字母顺序，通过相邻的单元格内的字母构成，其中“相邻”单元格是那些水平相邻或垂直相邻的单元格。
	同一个单元格内的字母不允许被重复使用。
	示例 1：
	输入：board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "ABCCED"
	输出：true

	示例 2：
	输入：board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "SEE"
	输出：true

	示例 3：
	输入：board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "ABCB"
	输出：false
	*/
	bool check(vector<vector<char>>& board, vector<vector<bool>>& visited, int i, int j, string& word, int k)
	{
		int m = board.size();
		int n = board[0].size();
		if (board[i][j] != word[k]) return false;// 当前字符不匹配
		if(k == word.size() -1) return true;// 如果已经到达字符串的末尾.length()与.size()作用基本相同

		visited[i][j] = true;//标记当前位置已经被访问
		// 四个方向：右、左、下、上
		int dx[4] = { 0,0,1,-1 };
		int dy[4] = { 1,-1,0,0 };

		for (int index = 0; index < 4; index++)
		{
			int newi = i + dx[index];
			int newj = j + dy[index];
			if (newi >= 0 && newi < m && newj >= 0 && newj < n && !visited[newi][newj])
			{
				bool flag = check(board, visited, newi, newj, word, k + 1);
				// 一旦找到匹配，停止搜索
				if (flag) return true;
			}
		}
		visited[i][j] = false;  // 回溯，标记当前位置为未访问
		return false;// 返回是否找到匹配
	}
	bool exist(vector<vector<char>>& board, string word) 
	{
		int m = board.size();
		int n = board[0].size();

		//用于记录访问状态 - 创建了一个 h 行 w 列的二维 vector<bool> 数组，每个元素默认值为 false。
		vector<vector<bool>> visited(m, vector<bool>(n, false));
		for (int i = 0; i < m; i++)
		{
			for (int j = 0; j < n; j++)
			{
				bool flag = check(board, visited, i, j, word, 0);
				if (flag) return true;// 如果找到匹配，返回 true
			}
		}
		return false;  // 如果没有找到匹配，返回 false
	}

	//分割回文串 - 131
	/*
	给你一个字符串 s，请你将 s 分割成一些子串，使每个子串都是回文串。返回 s 所有可能的分割方案。
	示例 1：
	输入：s = "aab"
	输出：[["a","a","b"],["aa","b"]]

	示例 2：
	输入：s = "a"
	输出：[["a"]]
	*/

	vector<vector<int>> f;// f[i][j] 为 true 表示 s[i...j] 是回文
	vector<vector<string>> ans_huiwen;// 存储所有分割方案
	vector<string> curr;// 当前的回文分割结果
	void backtrack_huiwen(const string& s,int i,int len)
	{
		// 当遍历到字符串的末尾时，记录当前的分割结果
		if (i == len)
		{
			ans_huiwen.push_back(curr);
			return;
		}
		for (int j = i; j < len; j++)
		{
			// 如果 s[i...j] 是回文
			if (f[i][j]) 
			{
				// 将回文子串添加到当前分割方案中
				curr.push_back(s.substr(i, j - i + 1));
				// 递归查找从 j+1 开始的剩余部分
				backtrack_huiwen(s, j + 1, len);
				// 回溯，撤销当前的选择
				curr.pop_back();
			}
		}
	}
	vector<vector<string>> partition(string s) 
	{
		int n = s.size();
		f.assign(n, vector<int>(n, true));// 初始化 DP 表，假设所有子串都是回文(n*n true)

		// 动态规划填充 f[i][j]
		for (int i = n - 1; i >= 0; i--)
		{
			for (int j = i + 1; j < n; j++)
			{
				// 当前子串是回文当且仅当首尾字符相同且中间子串是回文
				f[i][j] = (s[i] == s[j]) && f[i + 1][j - 1];
			}
		}
		// 从索引 0 开始递归查找所有的回文分割
		backtrack_huiwen(s,0,n);
		return ans_huiwen;  // 返回所有的分割方案
	}


	//N皇后 - 51
	/*
	按照国际象棋的规则，皇后可以攻击与之处在同一行或同一列或同一斜线上的棋子。
	n 皇后问题 研究的是如何将 n 个皇后放置在 n×n 的棋盘上，并且使皇后彼此之间不能相互攻击。
	给你一个整数 n ，返回所有不同的 n 皇后问题 的解决方案。
	每一种解法包含一个不同的 n 皇后问题 的棋子放置方案，该方案中 'Q' 和 '.' 分别代表了皇后和空位。

	示例 1：
	输入：n = 4
	输出：[[".Q..","...Q","Q...","..Q."],["..Q.","Q...","...Q",".Q.."]]
	解释：如上图所示，4 皇后问题存在两个不同的解法。
	
	示例 2：
	输入：n = 1
	输出：[["Q"]]
	*/
	//生成棋盘 
	/*
	示例：
	queens = [1, 3, 0, 2]
	[
	 ".Q..",
	 "...Q",
	 "Q...",
	 "..Q."
	 ]
	*/
	vector<string> generateBoard(vector<int>& queens, int n)
	{
		auto board = vector<string>();
		for (int i = 0; i < n; i++)
		{
			string row = string(n, '.');// 初始化一行，全部填充为 '.'
			row[queens[i]] = 'Q';// 将皇后放置在 queens[i] 列
			board.push_back(row);
		}
		return board;
	}

	//回溯
	void backtrackN(vector<vector<string>>& ans, vector<int>& queens, int n, int row, 
		unordered_set<int>& columns, unordered_set<int>& diagonals1, unordered_set<int>& diagonals2)
	{
		if (row == n)
		{
			// 如果所有行都放置完成，生成棋盘并记录解
			vector<string> board = generateBoard(queens, n);
			ans.push_back(board);
		}
		else
		{
			for (int i = 0; i < n; i++)
			{
				// 如果列或对角线被占用，则跳过
				if (columns.find(i) != columns.end())
				{
					continue;
				}
				int diagonal1 = row - i;//主对角线
				if (diagonals1.find(diagonal1) != diagonals1.end())
				{
					continue;
				}
				int diagonal2 = row + i; // 副对角线
				if (diagonals2.find(diagonal2) != diagonals2.end()) 
				{
					continue;
				}

				//做出选择
				queens[row] = i;// 将第 row 行的皇后放置在第 i 列
				columns.insert(i);// 标记列 i 被占用
				diagonals1.insert(diagonal1);
				diagonals2.insert(diagonal2);

				//尝试下一行
				backtrackN(ans, queens, n, row + 1, columns, diagonals1, diagonals2);

				//撤销选择
				queens[row] = -1;// 移除第 row 行的皇后
				columns.erase(i);         // 恢复列 i 的可用性
				diagonals1.erase(diagonal1); // 恢复主对角线的可用性
				diagonals2.erase(diagonal2); // 恢复副对角线的可用性
			}
		}
	}

	vector<vector<string>> solveNQueens(int n) 
	{
		auto ans = vector<vector<string>>();//储存所有解
		auto queens = vector<int>(n,- 1);// 存储每一行皇后所在的列
		auto columns = unordered_set<int>();// 记录已经被占用的列
		auto diagonals1 = unordered_set<int>();// 记录占用的主对角线 (row - col)
		auto diagonals2 = unordered_set<int>(); // 记录占用的副对角线 (row + col)
		backtrackN(ans,queens,n,0,columns, diagonals1,diagonals2);// 从第 0 行开始回溯
		return ans;
	}

};


////*******************************************    二分查找     ********************************************////
class Solution_BinarySearch
{
public:
	//搜索插入位置 - 简单
	/*
	给定一个排序数组和一个目标值，在数组中找到目标值，并返回其索引。
	如果目标值不存在于数组中，返回它将会被按顺序插入的位置。
	请必须使用时间复杂度为 O(log n) 的算法。

	示例 1:
	输入: nums = [1,3,5,6], target = 5
	输出: 2

	示例 2:
	输入: nums = [1,3,5,6], target = 2
	输出: 1

	示例 3:
	输入: nums = [1,3,5,6], target = 7
	输出: 4
	*/

	int searchInsert(vector<int>& nums, int target) 
	{
		int n = nums.size();
		int left = 0;
		int right = n - 1;

		while (left <= right)
		{
			/*
			计算中点：也可以写成 mid = left + (right - left) / 2。
			>> 1 表示右移一位，相当于除以 2。
			这样写可以避免(left + right) 的加法溢出问题。
			例如：若 left = 0，right = 3，则 mid = 1。
			*/
			int mid = ((right - left) >> 1) + left;

			if (target <= nums[mid])
			{
				right = mid - 1;
			}
			else
			{
				left = mid + 1;
			}
		}
		return left;
	}

	//搜索二维矩阵 - 74
	/*
	给你一个满足下述两条属性的 m x n 整数矩阵：
	每行中的整数从左到右按非严格递增顺序排列。
	每行的第一个整数大于前一行的最后一个整数。
	给你一个整数 target ，如果 target 在矩阵中，返回 true ；否则，返回 false 。

	示例 1：
	输入：matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]], target = 3
	输出：true

	示例 2：
	输入：matrix = [[1,3,5,7],[10,11,16,20],[23,30,34,60]], target = 13
	输出：false
	*/
	bool searchMatrix(vector<vector<int>>& matrix, int target) 
	{
		//使用 upper_bound 找到可能包含 target 的行
		/*
		功能：
		使用 upper_bound 找到第一个行 a，其首元素 a[0] 大于 target。
		由于 upper_bound 返回的是 第一个大于 的位置，所以目标值如果存在，应该位于 upper_bound 返回的位置之前的一行。
		
		详细解释：
		matrix.begin() 和 matrix.end()：定义了搜索的范围，即整个矩阵的行。
		target：要搜索的目标值。
		自定义比较函数 [](const int b, const vector<int> &a) { return b < a[0]; }：
		b 是一个整数（target）。
		a 是 matrix 中的一个行（vector<int>）。
		比较 b 是否小于行 a 的第一个元素 a[0]。
		该比较函数用于确定 upper_bound 的搜索逻辑。

		逻辑流程：
		upper_bound 将在矩阵的行中查找第一个行，其首元素大于 target。
		由于矩阵行的首元素递增，upper_bound 返回的位置即为 target 可能所在行的下一行。
		因此，target 应位于 upper_bound 返回的位置之前的一行。
		*/
		auto row = upper_bound(matrix.begin(), matrix.end(), target, 
			[](const int b, const vector<int> &a) 
			{
				return b < a[0];
			});
		//如果 upper_bound 返回的迭代器等于 matrix.begin()，意味着 target 小于矩阵中第一行的第一个元素。
		if (row == matrix.begin()) 
		{
			return false;
		}
		//调整迭代器到可能包含 target 的行
		--row;

		return binary_search(row->begin(), row->end(), target);
	}

	//在排序数组中查找元素的第一个和最后一个位置 - 34
	/*
	给你一个按照非递减顺序排列的整数数组 nums，和一个目标值 target。
	请你找出给定目标值在数组中的开始位置和结束位置。
	如果数组中不存在目标值 target，返回 [-1, -1]。
	你必须设计并实现时间复杂度为 O(log n) 的算法解决此问题。
	示例 1：
	输入：nums = [5,7,7,8,8,10], target = 8
	输出：[3,4]

	示例 2：
	输入：nums = [5,7,7,8,8,10], target = 6
	输出：[-1,-1]

	示例 3：
	输入：nums = [], target = 0
	输出：[-1,-1]
	*/
	//lower: 一个布尔值，表示是查找左边界还是右边界。true 表示查找左边界。false 表示查找右边界。
	int binarySearch(vector<int>& nums,int target,bool lower)
	{
		int left = 0;
		int right = (int)nums.size() - 1;
		int ans = (int)nums.size();

		while (left <= right)
		{
			int mid = (left + right) / 2;
			if (nums[mid] > target || (lower && nums[mid] >= target))
			{
				right = mid - 1;
				ans = mid;
			}
			else
			{
				left = mid + 1;
			}
		}
		return ans;
	}
	vector<int> searchRange(vector<int>& nums, int target) 
	{
		int leftIdx = binarySearch(nums, target, true);
		int rightIdx = binarySearch(nums, target, false) - 1;
		if (leftIdx <= rightIdx && rightIdx < nums.size() && nums[leftIdx] == target && nums[rightIdx] == target)
		{
			return vector<int>{leftIdx, rightIdx};
		}
		return vector<int>{-1, -1};
	}

	//搜索旋转排序数组 - 33
	/*
	整数数组 nums 按升序排列，数组中的值 互不相同 
	在传递给函数之前，nums 在预先未知的某个下标 k（0 <= k < nums.length）上进行了旋转，
	使数组变为 [nums[k], nums[k+1], ..., nums[n-1], nums[0], nums[1], ..., nums[k-1]]（下标 从 0 开始 计数）。
	例如， [0,1,2,4,5,6,7] 在下标 3 处经旋转后可能变为 [4,5,6,7,0,1,2] 。
	给你 旋转后 的数组 nums 和一个整数 target ，如果 nums 中存在这个目标值 target ，则返回它的下标，否则返回 -1 。
	你必须设计一个时间复杂度为 O(log n) 的算法解决此问题。

	示例 1：
	输入：nums = [4,5,6,7,0,1,2], target = 0
	输出：4

	示例 2：
	输入：nums = [4,5,6,7,0,1,2], target = 3
	输出：-1

	示例 3：
	输入：nums = [1], target = 0
	输出：-1
	*/
	int search(vector<int>& nums, int target) 
	{
		//处理特殊情况
		int n = (int)nums.size();
		if (!n)
		{
			return -1;
		}
		if (n == 1)
		{
			return nums[0] == target ? 0 : -1;
		}

		int left = 0;
		int right = n - 1;
		while (left <= right)
		{
			int mid = (left + right) / 2;
			if (nums[mid] == target)
			{
				return mid;
			}
			if (nums[0] <= nums[mid])//判断左半部分是否有序
			{
				if (nums[0] <= target && target < nums[mid])//检查 target 是否落在 [nums[0], nums[mid]) 范围内
				{
					right = mid - 1;//在范围内：将右边界收缩到 mid - 1。
				}
				else
				{
					left = mid + 1;//不在范围内：将左边界扩大到 mid + 1。
				}
			}
			else//如果左半部分不是有序的，那么右半部分一定是有序的。
			{
				if (nums[mid] < target && target <= nums[n - 1])//判断 target 是否落在 (nums[mid], nums[n-1]] 范围内
				{
					left = mid + 1;//在范围内：将左边界扩大到 mid + 1。
				}
				else
				{
					right = mid - 1;//不在范围内：将右边界收缩到 mid - 1。
				}
			}
		}
		return -1;
	}

	//寻找旋转排序数组中的最小值 - 153
	/*
	已知一个长度为 n 的数组，预先按照升序排列，经由 1 到 n 次 旋转 后，得到输入数组。
	例如，原数组 nums = [0,1,2,4,5,6,7] 在变化后可能得到：
	若旋转 4 次，则可以得到 [4,5,6,7,0,1,2]
	若旋转 7 次，则可以得到 [0,1,2,4,5,6,7]
	注意，数组 [a[0], a[1], a[2], ..., a[n-1]] 旋转一次 的结果为数组 [a[n-1], a[0], a[1], a[2], ..., a[n-2]] 。
	给你一个元素值 互不相同 的数组 nums ，它原来是一个升序排列的数组，并按上述情形进行了多次旋转。
	请你找出并返回数组中的 最小元素 。
	你必须设计一个时间复杂度为 O(log n) 的算法解决此问题。
	示例 1：
	输入：nums = [3,4,5,1,2]
	输出：1
	解释：原数组为 [1,2,3,4,5] ，旋转 3 次得到输入数组。

	示例 2：
	输入：nums = [4,5,6,7,0,1,2]
	输出：0
	解释：原数组为 [0,1,2,4,5,6,7] ，旋转 3 次得到输入数组。

	示例 3：
	输入：nums = [11,13,15,17]
	输出：11
	解释：原数组为 [11,13,15,17] ，旋转 4 次得到输入数组。
	*/
	int findMin(vector<int>& nums) 
	{
		int left = 0;
		int right = nums.size() - 1;
		//开始二分查找
		while (left<right)
		{
			//int pivot = low + (high - low) / 2; 和 (high + low) / 2 计算的结果在数学上等价，
			//但在实际编程中存在一些重要的差异，主要涉及到整数溢出的风险。即left+right 可能溢出
			int mid = left + (right - left) / 2;
			//说明mid->right 是递增的，最小值不在[mid->right],但可能是mid
			if (nums[mid] < nums[right])
			{
				right = mid;//更新右边界，将right 移动到 mid搜索区域变为[left,mid]
			}
			else//说明最小值在[mid+1,right]
			{
				left = mid + 1; //缩小搜索范围为[mid + 1, right]。
			}
		}
		return nums[left];
	}


	//寻找两个正序数组中的中位数 - 4
	/*
	给定两个大小分别为 m 和 n 的正序（从小到大）数组 nums1 和 nums2。请你找出并返回这两个正序数组的 中位数 。
	算法的时间复杂度应该为 O(log (m+n)) 。
	示例 1：
	输入：nums1 = [1,3], nums2 = [2]
	输出：2.00000
	解释：合并数组 = [1,2,3] ，中位数 2

	示例 2：
	输入：nums1 = [1,2], nums2 = [3,4]
	输出：2.50000
	解释：合并数组 = [1,2,3,4] ，中位数 (2 + 3) / 2 = 2.5
	*/
	int findKth(vector<int>& nums1, vector<int>& nums2, int k)
	{
		/* 主要思路：要找到第 k (k>1) 小的元素，那么就取 pivot1 = nums1[k/2-1] 和 pivot2 = nums2[k/2-1] 进行比较
		 * 这里的 "/" 表示整除
		 * nums1 中小于等于 pivot1 的元素有 nums1[0 .. k/2-2] 共计 k/2-1 个
		 * nums2 中小于等于 pivot2 的元素有 nums2[0 .. k/2-2] 共计 k/2-1 个
		 * 取 pivot = min(pivot1, pivot2)，两个数组中小于等于 pivot 的元素共计不会超过 (k/2-1) + (k/2-1) <= k-2 个
		 * 这样 pivot 本身最大也只能是第 k-1 小的元素
		 * 如果 pivot = pivot1，那么 nums1[0 .. k/2-1] 都不可能是第 k 小的元素。把这些元素全部 "删除"，剩下的作为新的 nums1 数组
		 * 如果 pivot = pivot2，那么 nums2[0 .. k/2-1] 都不可能是第 k 小的元素。把这些元素全部 "删除"，剩下的作为新的 nums2 数组
		 * 由于我们 "删除" 了一些元素（这些元素都比第 k 小的元素要小），因此需要修改 k 的值，减去删除的数的个数
		 */

		int m = nums1.size();
		int n = nums2.size();
		int index1 = 0; //在nums1中的起始位置。
		int index2 = 0; //在nums2中的起始位置。

		while (true)
		{
			//处理边界
			//如果 nums1 的所有元素都被排除，则直接返回 nums2 的第 k 个元素。
			if (index1 == m) return nums2[index2 + k - 1];
			if (index2 == n) return nums1[index1 + k - 1];
			//如果k = 1，则返回两个数组中较小的第一个元素。
			if (k == 1) return min(nums1[index1], nums2[index2]);
			
			//正常情况
			int newIndex1 = min(index1 + k / 2 - 1, m - 1);//m - 1 和 n - 1：防止越界。如果数组剩余的元素不足 k / 2 个，则取到数组的最后一个元素。
			int newIndex2 = min(index2 + k / 2 - 1, n - 1);
			if (nums1[newIndex1] < nums2[newIndex2])
			{
				k -= newIndex1 - index1 + 1;
				index1 = newIndex1 + 1;
			}
			else
			{
				k -= newIndex2 - index2 + 1;
				index2 = newIndex2 + 1;
			}
		}
	}
	double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2)
	{
		int len = nums1.size() + nums2.size();
		if (len % 2 == 1)
		{
			return findKth(nums1, nums2, (len + 1) / 2);
		}
		else
		{
			return (findKth(nums1, nums2, len / 2) + findKth(nums1, nums2, len / 2 + 1)) / 2.0;
		}
	}

};


////*******************************************    栈     ********************************************////
class Solution_Stack
{
public:
	//有效的括号 - 20
	/*
	给定一个只包括 '('，')'，'{'，'}'，'['，']' 的字符串 s ，判断字符串是否有效。
	有效字符串需满足：
	左括号必须用相同类型的右括号闭合。
	左括号必须以正确的顺序闭合。
	每个右括号都有一个对应的相同类型的左括号。
	示例 1：
	输入：s = "()"
	输出：true

	示例 2：
	输入：s = "()[]{}"
	输出：true

	示例 3：
	输入：s = "(]"
	输出：false

	示例 4：
	输入：s = "([])"
	输出：true
	*/
	bool isValid(string s) 
	{
		int n = s.size();
		//提前判断字符串长度
		if (n % 2 == 1)
		{
			return false;
		}
		//建立括号配对关系
		unordered_map<char, char> pairs =
		{
			{')','('},
			{']', '['},
			{'}', '{'}
		};
		//初始化栈
		stack<char> stk;
		for (char ch : s)
		{
			if (pairs.count(ch))//如果是右括号，找栈的最上边是否为其对应的左括号
			{
				if (stk.empty() || stk.top() != pairs[ch])
				{
					return false;
				}
				stk.pop();
			}
			else //如果是左括号
			{
				stk.push(ch);
			}
		}
		//最后检查栈是否为空
		return stk.empty();
	}


	//最小栈 - 155
	/*
	设计一个支持 push ，pop ，top 操作，并能在常数时间内检索到最小元素的栈。
	实现 MinStack 类:
	MinStack() 初始化堆栈对象。
	void push(int val) 将元素val推入堆栈。
	void pop() 删除堆栈顶部的元素。
	int top() 获取堆栈顶部的元素。
	int getMin() 获取堆栈中的最小元素。

	示例 1:
	输入：
	["MinStack","push","push","push","getMin","pop","top","getMin"]
	[[],[-2],[0],[-3],[],[],[],[]]
	输出：
	[null,null,null,null,-3,null,0,-2]

	解释：
	MinStack minStack = new MinStack();
	minStack.push(-2);
	minStack.push(0);
	minStack.push(-3);
	minStack.getMin();   --> 返回 -3.
	minStack.pop();
	minStack.top();      --> 返回 0.
	minStack.getMin();   --> 返回 -2.
	*/
	class MinStack 
	{
		stack<int> x_stack; // 主栈，用于存储所有压入的元素
		stack<int> min_stack;// 辅助栈，用于存储当前最小值
	public:
		//构造函数
		MinStack() 
		{
			/*
			初始化 min_stack 时，先压入一个特殊的值 INT_MAX（整型的最大值）。
			这是为了确保在主栈为空时，min_stack 也不为空，从而避免边界条件出错。
			后续每次调用 getMin() 时，min_stack 始终有一个有效值。
			*/
			min_stack.push(INT_MAX);
		}
		//压入
		void push(int x) 
		{
			x_stack.push(x);//将元素 x 压入主栈。
			//将当前元素 x 与辅助栈的栈顶元素（当前最小值）进行比较，将较小值压入 min_stack。
			//这样，min_stack 的栈顶始终保持主栈当前的最小值。
			min_stack.push(min(min_stack.top(), x));
		}
		//弹出
		void pop() 
		{
			x_stack.pop();
			min_stack.pop();
		}
		//返回主栈 x_stack 的栈顶元素，即用户最后压入的值。
		int top() 
		{
			return x_stack.top();
		}
		//返回辅助栈 min_stack 的栈顶元素，即当前主栈中所有元素的最小值。
		int getMin() 
		{
			return min_stack.top();
		}
	};


	//字符串解码 - 394
	/*
	给定一个经过编码的字符串，返回它解码后的字符串。
	编码规则为: k[encoded_string]，表示其中方括号内部的 encoded_string 正好重复 k 次。注意 k 保证为正整数。
	你可以认为输入字符串总是有效的；输入字符串中没有额外的空格，且输入的方括号总是符合格式要求的。
	此外，你可以认为原始数据不包含数字，所有的数字只表示重复的次数 k ，例如不会出现像 3a 或 2[4] 的输入。
	示例 1：
	输入：s = "3[a]2[bc]"
	输出："aaabcbc"

	示例 2：
	输入：s = "3[a2[c]]"
	输出："accaccacc"

	示例 3：
	输入：s = "2[abc]3[cd]ef"
	输出："abcabccdcdcdef"

	示例 4：
	输入：s = "abc3[cd]xyz"
	输出："abccdcdcdxyz"
	*/
	//返回完整的数（双数等）
	string getDigits(string& s, size_t& index)
	{
		string ret = "";
		while (isdigit(s[index]))
		{
			ret.push_back(s[index++]);
		}
		return ret;
	}
	//将字符串向量 v 中的所有字符串拼接成一个完整字符串。假设 v 为 {"a", "b", "c"}，返回结果为 "abc"。
	string getString(vector<string>& v)
	{
		string ret;
		for (const auto& s : v)
		{
			ret += s;
		}
		return ret;
	}

	string decodeString(string s) 
	{
		vector<string> stk;//使用一个字符串向量 stk 模拟栈。栈中存储的是数字、字母或解码后的子字符串。
		size_t index = 0;// 标记当前解析到的字符串位置
		while (index < s.size())
		{
			char cur = s[index];
			if (isdigit(cur))//检查参数是否为十进制数字字符(判断括号内是否为0~9的数字。)
			{
				string digits = getDigits(s, index);
				stk.push_back(digits);
			}
			else if(isalpha(cur) || cur == '[')//字母或左括号
			{
				stk.push_back(string(1, s[index++]));
			}
			else//右括号 ']'
			{
				index++;
				vector<string> sub;
				while (stk.back() != "[")
				{
					sub.push_back(stk.back());
					stk.pop_back();
				}
				reverse(sub.begin(), sub.end());//翻转
				stk.pop_back();//弹出左括号
				int repTime = stoi(stk.back());// 获取重复次数使用 stoi 将其转换为整数，并从栈中弹出。
				stk.pop_back();
				string t;
				string o = getString(sub);
				while (repTime--)
				{
					t += o;// 构造解码字符串
				}
				stk.push_back(t);// 解码字符串进栈
			}
		}
		return getString(stk);
	}

	//每日温度 - 739
	/*
	给定一个整数数组 temperatures ，表示每天的温度，返回一个数组 answer ，
	其中 answer[i] 是指对于第 i 天，下一个更高温度出现在几天后。
	如果气温在这之后都不会升高，请在该位置用 0 来代替。
	示例 1:
	输入: temperatures = [73,74,75,71,69,72,76,73]
	输出: [1,1,4,2,1,1,0,0]

	示例 2:
	输入: temperatures = [30,40,50,60]
	输出: [1,1,1,0]

	示例 3:
	输入: temperatures = [30,60,90]
	输出: [1,1,0]
	*/
	vector<int> dailyTemperatures(vector<int>& temperatures) 
	{
		int n = temperatures.size();//获取数组的大小
		vector<int> ans(n);//初始化返回的结果数组
		stack<int> s;//用一个栈来存储温度的下标，栈的作用是帮助我们找到温度上升的天数
		//遍历所有天数
		for (int i = 0; i < n; i++)
		{
			//当栈不为空且当前温度大于栈顶温度的温度时
			while (!s.empty() && temperatures[i] > temperatures[s.top()])
			{
				int previousIndex = s.top();//获取栈顶的下标
				ans[previousIndex] = i - previousIndex;//计算当前天与栈顶天数的差，表示温度升高的天数
				s.pop();// 弹出栈顶元素
			}
			s.push(i);// 将当前天的下标压入栈
		}
		return ans;// 返回结果数组
	}
	
	//柱状图中最大的矩形 - 84
	/*
	给定 n 个非负整数，用来表示柱状图中各个柱子的高度。每个柱子彼此相邻，且宽度为 1 。
	求在该柱状图中，能够勾勒出来的矩形的最大面积。

	示例 1:
	输入：heights = [2,1,5,6,2,3]
	输出：10
	解释：最大的矩形为图中红色区域，面积为 10

	示例 2：
	输入： heights = [2,4]
	输出： 4
	*/
	int largestRectangleArea(vector<int>& heights) 
	{
		int n = heights.size();//获取柱状图数组的大小。
		vector<int> left(n);
		vector<int> right(n);//分别存储每个柱子的 左边界 和 右边界。
		stack<int> mono_stack;//栈用于存储柱子的索引，保证栈中柱子的高度是单调递增的。
		//计算左边界 left[]
		for (int i = 0; i < n; i++)
		{
			/*
			我们从左到右遍历柱子（i 从 0 到 n-1），对于每个柱子 heights[i]，我们想找到它的 左边界，
			即找到一个比它 矮 的柱子。如果当前柱子 heights[i] 比栈顶的柱子矮，栈顶柱子就不能再扩展当前矩形了，
			所以弹出栈顶元素。
			*/
			while (!mono_stack.empty() && heights[mono_stack.top()] >= heights[i])
			{
				mono_stack.pop();
			}
			//如果栈为空，说明没有比当前柱子矮的柱子，当前柱子的左边界是 -1（即从最左边开始）；
			//否则，栈顶元素就是当前柱子的左边界。
			left[i] = (mono_stack.empty() ? -1 : mono_stack.top());
			//最后将当前柱子的索引 i 压入栈中，以便后续计算其他柱子的左边界。
			mono_stack.push(i);
		}
		//计算右边界 right[]
		mono_stack = stack<int>();// 清空栈
		for (int i = n - 1; i >= 0; i--)
		{
			/*
			我们从右到左遍历柱子（i 从 n-1 到 0），对于每个柱子 heights[i]，
			我们想找到它的 右边界，即找到一个比它 矮 的柱子。
			如果当前柱子 heights[i] 比栈顶的柱子矮，栈顶柱子就不能再扩展当前矩形了，所以弹出栈顶元素。
			*/
			while (!mono_stack.empty() && heights[mono_stack.top()] >= heights[i])
			{
				mono_stack.pop();
			}
			//如果栈为空，说明没有比当前柱子矮的柱子，当前柱子的右边界是 n（即直到数组的最后一项）；
			//否则，栈顶元素就是当前柱子的右边界。
			right[i] = (mono_stack.empty() ? n : mono_stack.top());
			mono_stack.push(i); //最后将当前柱子的索引 i 压入栈中。
		}
		// 计算最大矩形面积
		int ans = 0;
		for (int i = 0; i < n; i++)
		{
			//heights[i]左右找第一个比他矮的，目的是计算heights[i]与>=heights[i]的柱子 之间的宽度！
			ans = max(ans, (right[i] - left[i] - 1) * heights[i]);
		}
		return ans;
	}

};


////*******************************************    堆     ********************************************////
class Solution_Heap
{
public:
	//数组中的第K个最大元素
	/*
	给定整数数组 nums 和整数 k，请返回数组中第 k 个最大的元素。
	请注意，你需要找的是数组排序后的第 k 个最大的元素，而不是第 k 个不同的元素。
	你必须设计并实现时间复杂度为 O(n) 的算法解决此问题。
	示例 1:
	输入: [3,2,1,5,6,4], k = 2
	输出: 5

	示例 2:
	输入: [3,2,3,1,2,4,5,5,6], k = 4
	输出: 4
	*/
	//这是堆调整的核心函数，用来维护最大堆的性质。
	void maxHeapify(vector<int>& nums, int i, int heapSize)
	{
		//计算左右子节点的索引：
		int left = i * 2 + 1;
		int right = i * 2 + 2;
		int maxIndex = i;
		//寻找当前节点和左右子节点中最大的值：
		if (left < heapSize && nums[left] > nums[maxIndex])
		{
			//如果左子节点的值大于当前节点，更新 largest 为左子节点索引。
			maxIndex = left;
		}
		if (right < heapSize && nums[right] > nums[maxIndex])
		{
			//如果右子节点的值大于 largest，更新 largest 为右子节点索引。
			maxIndex = right;
		}
		//如果 largest 不是当前节点：
		if (maxIndex != i)
		{
			//交换当前节点与最大值所在的子节点。递归调整被交换的子节点，确保子树仍然满足最大堆的性质。
			swap(nums[i], nums[maxIndex]);
			maxHeapify(nums, maxIndex, heapSize);
		}
	}

	//构建最大堆，将一个无序数组调整为最大堆。
	void buildMaxHeap(vector<int>& nums, int heapSize)
	{
		for (int i = heapSize / 2 - 1; i >= 0; i--)
		{
			maxHeapify(nums, i, heapSize);
		}
	}
	int findKthLargest(vector<int>& nums, int k) 
	{
		int heapSize = nums.size();
		//构建最大堆：
		buildMaxHeap(nums, heapSize);
		//依次将堆顶元素移到数组末尾：
		for (int i = nums.size() - 1; i >= nums.size() - k + 1; i--)
		{
			swap(nums[0], nums[i]);
			heapSize--;
			maxHeapify(nums, 0, heapSize);
		}
		//返回第 k 大的元素：
		return nums[0];
	}


	//347_前K个高频元素_中等
	/*
	给你一个整数数组 nums 和一个整数 k ，请你返回其中出现频率前 k 高的元素。你可以按 任意顺序 返回答案。
	示例 1:
	输入: nums = [1,1,1,2,2,3], k = 2
	输出: [1,2]

	示例 2:
	输入: nums = [1], k = 1
	输出: [1]
	*/
	//自定义排序规则，用于比较两个 pair 的第二个元素（即数字的出现次数）。
	static bool cmp(pair<int, int>& m, pair<int, int>& n)
	{
		//m.second > n.second 表示按照 降序排列（出现次数越多的元素优先级越高）
		return m.second > n.second;
	}

	vector<int> topKFrequent(vector<int>& nums, int k) 
	{
		//用 unordered_map 统计每个数字出现的次数。键：数字。值：该数字在数组中的出现次数。
		unordered_map<int, int> occurrences;
		for (auto& v : nums)
		{
			occurrences[v]++;
		}
		
		/*
		定义优先队列：priority_queue
		作用：用优先队列（小顶堆）存储频率最高的 k 个数字。
		pair<int, int>：队列中存储数字及其出现次数。
		vector<pair<int, int>>：用作存储容器。
		decltype(&cmp)：指定自定义的排序规则 cmp。

		特点：
		优先队列的 顶端 存储当前 k 个元素中出现次数最小的元素。
		优先队列的大小限制为 k。
		*/
		priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(&cmp)> q(cmp);
		//构造优先队列
		for (auto& [num, count] : occurrences)
		{
			if (q.size() == k)// 如果堆已满，比较堆顶元素
			{
				if (q.top().second < count)
				{
					q.pop();// 弹出堆顶
					q.emplace(num, count);// 插入新的元素
				}
			}
			else// 如果堆未满，直接插入
			{
				q.emplace(num, count);
			}
		}

		//提取结果 - 从优先队列中依次弹出元素，将其对应的数字存入结果数组 ans
		vector<int> ans;
		while (!q.empty())
		{
			ans.emplace_back(q.top().first);
			q.pop();
		}
		return ans;
	}


	//数据流的中位数 - 295
	/*
	中位数是有序整数列表中的中间值。如果列表的大小是偶数，则没有中间值，中位数是两个中间值的平均值。
	例如 arr = [2,3,4] 的中位数是 3 。
	例如 arr = [2,3] 的中位数是 (2 + 3) / 2 = 2.5 。
	实现 MedianFinder 类:
	MedianFinder() 初始化 MedianFinder 对象。
	void addNum(int num) 将数据流中的整数 num 添加到数据结构中。
	double findMedian() 返回到目前为止所有元素的中位数。与实际答案相差 10-5 以内的答案将被接受。
	示例 1：
	输入
	["MedianFinder", "addNum", "addNum", "findMedian", "addNum", "findMedian"]
	[[], [1], [2], [], [3], []]
	输出
	[null, null, null, 1.5, null, 2.0]

	解释
	MedianFinder medianFinder = new MedianFinder();
	medianFinder.addNum(1);    // arr = [1]
	medianFinder.addNum(2);    // arr = [1, 2]
	medianFinder.findMedian(); // 返回 1.5 ((1 + 2) / 2)
	medianFinder.addNum(3);    // arr[1, 2, 3]
	medianFinder.findMedian(); // return 2.0
	*/
	class MedianFinder 
	{
	public:
		/*
		queMin：最大堆，用于保存数据流中较小的一半元素。
		堆顶 queMin.top() 是当前较小一半元素中的最大值。
		*/
		priority_queue<int, vector<int>, less<int>> queMin;
		/*
		queMax：最小堆，用于保存数据流中较大的一半元素。
		堆顶 queMax.top() 是当前较大一半元素中的最小值。
		*/
		priority_queue<int, vector<int>, greater<int>>queMax;

		MedianFinder(){}

		void addNum(int num) 
		{
			//判断 num 应插入哪一个堆：
			//如果 num 小于等于 queMin 的堆顶（较小一半的最大值），num 应属于较小的一半，插入 queMin。
			if (queMin.empty() || num <= queMin.top())
			{
				queMin.push(num);
				//平衡两个堆的大小：如果 queMin 比 queMax 多两个元素：将 queMin 的堆顶移动到 queMax。
				if (queMax.size() + 1 < queMin.size())
				{
					queMax.push(queMin.top());
					queMin.pop();
				}
			}
			//否则，num 属于较大的一半，插入 queMax。
			else
			{
				queMax.push(num);
				//平衡两个堆的大小：如果 queMax 比 queMin多一个元素：将 queMax 的堆顶移动到 queMin。
				if (queMax.size() > queMin.size())
				{
					queMin.push(queMax.top());
					queMax.pop();
				}
			}
		}
		/*
		堆大小不相等：
		如果 queMin 比 queMax 多 1 个元素：
		中位数为 queMin.top()，即较小一半的最大值。

		堆大小相等：
		如果两个堆大小相等：
		中位数为 queMin.top() 和 queMax.top() 的平均值。
		*/
		double findMedian() 
		{
			if (queMin.size() > queMax.size())
			{
				return queMin.top();
			}
			return (queMin.top() + queMax.top()) / 2.0;
		}
	};
};


////*******************************************    贪心算法     ********************************************////
class Solution_GreedyAlgorithm
{
public:
	//买卖股票的最佳时机 - 121
	/*
	给定一个数组 prices ，它的第 i 个元素 prices[i] 表示一支给定股票第 i 天的价格。
	你只能选择 某一天 买入这只股票，并选择在 未来的某一个不同的日子 卖出该股票。
	设计一个算法来计算你所能获取的最大利润。
	返回你可以从这笔交易中获取的最大利润。如果你不能获取任何利润，返回 0 。

	示例 1：
	输入：[7,1,5,3,6,4]
	输出：5
	解释：在第 2 天（股票价格 = 1）的时候买入，在第 5 天（股票价格 = 6）的时候卖出，最大利润 = 6-1 = 5 。
		 注意利润不能是 7-1 = 6, 因为卖出价格需要大于买入价格；同时，你不能在买入前卖出股票。

	示例 2：
	输入：prices = [7,6,4,3,1]
	输出：0
	解释：在这种情况下, 没有交易完成, 所以最大利润为 0。
	*/

#include <vector>
#include <algorithm>

class Solution {
public:
    int maxProfit(std::vector<int>& prices) {
        int n = prices.size();
        if (n == 0) return 0;

        std::vector<std::vector<int>> dp(n, std::vector<int>(2, 0));
        dp[0][0] = 0;            // 第一天不持股，利润为 0
        dp[0][1] = -prices[0];   // 第一天持股，利润为 -prices[0]

        for (int i = 1; i < n; ++i) {
            dp[i][0] = std::max(dp[i-1][0], dp[i-1][1] + prices[i]);
            dp[i][1] = std::max(dp[i-1][1], -prices[i]);
        }

        return dp[n-1][0];
    }
};




	int maxProfit(vector<int>& prices) 
	{
		int inf = 1e9;
		int minprice = inf;
		int maxprofit = 0;
		for (int price : prices)
		{
			maxprofit = max(maxprofit, price - minprice);
			minprice = min(minprice, price);
		}
		return maxprofit;
	}

	//跳跃游戏 - 55
	/*
	给你一个非负整数数组 nums ，你最初位于数组的 第一个下标 。数组中的每个元素代表你在该位置可以跳跃的最大长度。
	判断你是否能够到达最后一个下标，如果可以，返回 true ；否则，返回 false 。
	示例 1：
	输入：nums = [2,3,1,1,4]
	输出：true
	解释：可以先跳 1 步，从下标 0 到达下标 1, 然后再从下标 1 跳 3 步到达最后一个下标。

	示例 2：
	输入：nums = [3,2,1,0,4]
	输出：false
	解释：无论怎样，总会到达下标为 3 的位置。但该下标的最大跳跃长度是 0 ， 所以永远不可能到达最后一个下标。
	*/
	bool canJump(vector<int>& nums) 
	{
		int n = nums.size();
		int rightmost = 0;//初始化为 0，表示目前只能到达起点。
		for (int i = 0; i < n; i++)
		{
			if (i <= rightmost)
			{
				rightmost = max(rightmost, i + nums[i]);
				if (rightmost >= n - 1) 
				{
					return true;
				}
			}
		}
		return false;
	}

	//跳跃游戏Ⅱ - 45
	/*
	给定一个长度为 n 的 0 索引整数数组 nums。初始位置为 nums[0]。
	每个元素 nums[i] 表示从索引 i 向前跳转的最大长度。换句话说，如果你在 nums[i] 处，你可以跳转到任意 nums[i + j] 处:
	0 <= j <= nums[i] 
	i + j < n
	返回到达 nums[n - 1] 的最小跳跃次数。生成的测试用例可以到达 nums[n - 1]。
	示例 1:
	输入: nums = [2,3,1,1,4]
	输出: 2
	解释: 跳到最后一个位置的最小跳跃数是 2。
		 从下标为 0 跳到下标为 1 的位置，跳 1 步，然后跳 3 步到达数组的最后一个位置。

	示例 2:
	输入: nums = [2,3,0,1,4]
	输出: 2
	*/
	int jump(vector<int>& nums) 
	{
		int maxPos = 0;//maxPos 初始化为 0，表示最远可达位置。
		int n = nums.size();
		int end = 0;//end 初始化为 0，表示当前跳跃范围的终点。
		int ans = 0;//ans 初始化为 0，记录跳跃次数。
		for (int i = 0; i < n - 1; i++)
		{
			//当前能跳到的位置是 𝑖+nums[𝑖] 通过取最大值更新 maxPos，记录当前范围内最远可以跳到的位置。
			maxPos = max(maxPos, i + nums[i]);
			//判断是否需要增加跳跃次数
			/*
			如果当前索引 i 到达了当前跳跃范围的终点 end：
			更新跳跃范围的终点为 maxPos，即扩展到当前范围内的最远位置。
			增加跳跃次数 step，表示完成了一次跳跃。
			*/
			if (i == end)
			{
				end = maxPos;
				ans++;
			}
		}
		return ans;
	}


	//划分字母区间 - 763
	/*
	给你一个字符串 s 。我们要把这个字符串划分为尽可能多的片段，同一字母最多出现在一个片段中。
	注意，划分结果需要满足：将所有划分结果按顺序连接，得到的字符串仍然是 s 。
	返回一个表示每个字符串片段的长度的列表。
	示例 1：
	输入：s = "ababcbacadefegdehijhklij"
	输出：[9,7,8]
	解释：
	划分结果为 "ababcbaca"、"defegde"、"hijhklij" 。
	每个字母最多出现在一个片段中。
	像 "ababcbacadefegde", "hijhklij" 这样的划分是错误的，因为划分的片段数较少。 

	示例 2：
	输入：s = "eccbbbbdec"
	输出：[10]
	*/
	vector<int> partitionLabels(string s) 
	{
		//last[26] 数组：用来记录每个字符最后出现的位置，
		//last[i] 表示字符 i 在字符串 s 中最后一次出现的位置（索引）。
		//我们只考虑小写字母 'a' 到 'z'，因此数组的大小为 26。
		int n = s.size();
		vector<int> last(26);
		//填充 last[] 数组
		for (int i = 0; i < n; i++)
		{
			/*
			通过遍历字符串 s，我们更新 last[] 数组。
			s[i] - 'a' 将字符转换为对应的数组索引，
			last[s[i] - 'a'] = i 记录该字符的最后出现位置。
			*/
			last[s[i] - 'a'] = i;
		}
		vector<int> ans;
		int start = 0;
		int end = 0;
		//遍历字符串并进行分割
		for (int i = 0; i < n; i++)
		{
			/*
			对于当前字符 s[i]，我们将 end 更新为当前字符的最后位置和之前 end 中记录的最大值。
			这样我们就得到了当前子字符串的最远边界（即包含了所有字符的“最后出现位置”）。
			*/
			end = max(end, last[s[i] - 'a']);
			/*
			如果当前索引 i 达到了 end，说明从 start 到 i 的这一段子字符串可以作为一个有效的分割，
			因为所有在该子字符串中的字符在整个字符串中都不会再出现了。
			我们将当前子字符串的长度 end - start + 1 添加到 ans中，
			并更新 start = end + 1，准备开始新的子字符串。
			*/
			if (i == end)
			{
				ans.push_back(end - start + 1);
				start = end + 1;
			}
		}
		return ans;
	}
};


////*******************************************    动态规划     ********************************************////
class Solution_DynamicProgramming
{
public:
	//爬楼梯
	/*
	假设你正在爬楼梯。需要 n 阶你才能到达楼顶。
	每次你可以爬 1 或 2 个台阶。你有多少种不同的方法可以爬到楼顶呢？
	示例 1：
	输入：n = 2
	输出：2
	解释：有两种方法可以爬到楼顶。
	1. 1 阶 + 1 阶
	2. 2 阶

	示例 2：
	输入：n = 3
	输出：3
	解释：有三种方法可以爬到楼顶。
	1. 1 阶 + 1 阶 + 1 阶
	2. 1 阶 + 2 阶
	3. 2 阶 + 1 阶
	*/
	int climbStairs(int n) 
	{
		int p = 0;//表示到前前一个台阶的方法数，初始化为 0，因为还没开始爬。
		int q = 0;//表示到前一个台阶的方法数，初始化为 0，因为还没开始爬。
		int ans = 1;//表示当前台阶的方法数，初始化为 1，假设爬第 0 阶有 1 种方式（即站在原地）
		for (int i = 0; i < n; i++)
		{
			p = q;//将 q 的值赋给 p，即更新 p 为上一轮的 q，表示前前一个台阶的方法数。
			q = ans; //将 ans 的值赋给 q，即更新 q 为上一轮的 ans，表示前一个台阶的方法数。
			ans = p + q;//到第 i 阶的方法数等于到i−1 阶的方法数加上到第i−2 阶的方法数。
		}
		return ans;
	}

	//杨辉三角 - 118
	/*
	给定一个非负整数 numRows，生成「杨辉三角」的前 numRows 行。
	在「杨辉三角」中，每个数是它左上方和右上方的数的和。
	示例 1:
	输入: numRows = 5
	输出: [[1],[1,1],[1,2,1],[1,3,3,1],[1,4,6,4,1]]

	示例 2:
	输入: numRows = 1
	输出: [[1]]
	*/
	vector<vector<int>> generate(int numRows) 
	{
		//声明一个二维向量 ans，用于存储杨辉三角的每一行。
		vector<vector<int>> ans(numRows);
		for (int i = 0; i < numRows; i++)
		{
			ans[i].resize(i + 1);
			ans[i][0] = ans[i][i] = 1;
			for (int j = 1; j < i; j++)
			{
				ans[i][j] = ans[i - 1][j] + ans[i - 1][j - 1];
			}
		}
		return ans;
	}

	//打家劫舍 - 198
	/*
	你是一个专业的小偷，计划偷窃沿街的房屋。每间房内都藏有一定的现金，
	影响你偷窃的唯一制约因素就是相邻的房屋装有相互连通的防盗系统，
	如果两间相邻的房屋在同一晚上被小偷闯入，系统会自动报警。
	给定一个代表每个房屋存放金额的非负整数数组，计算你 不触动警报装置的情况下 ，一夜之内能够偷窃到的最高金额。
	示例 1：
	输入：[1,2,3,1]
	输出：4
	解释：偷窃 1 号房屋 (金额 = 1) ，然后偷窃 3 号房屋 (金额 = 3)。
		 偷窃到的最高金额 = 1 + 3 = 4 。

	示例 2：
	输入：[2,7,9,3,1]
	输出：12
	解释：偷窃 1 号房屋 (金额 = 2), 偷窃 3 号房屋 (金额 = 9)，接着偷窃 5 号房屋 (金额 = 1)。
		 偷窃到的最高金额 = 2 + 9 + 1 = 12 。
	*/
	int rob(vector<int>& nums) 
	{
		int n = nums.size();
		//特殊1
		if (n == 1) return nums[0];
		//初始化动态规划数组
		vector<int>dp = vector<int>(n, 0);//创建一个大小为 size 的动态规划数组 dp，初始值为 0。
		dp[0] = nums[0];//抢劫第一个房子的金额
		dp[1] = max(nums[0], nums[1]); //抢劫第一个或第二个房子金额的最大值。
		// 递推计算
		for (int i = 2; i < n; i++)
		{
			dp[i] = max(dp[i - 2] + nums[i], dp[i - 1]);
		}
		return dp[n - 1];
	}

	//完全平方数 - 279
	/*
	给你一个整数 n ，返回 和为 n 的完全平方数的最少数量 。
	完全平方数 是一个整数，其值等于另一个整数的平方；
	换句话说，其值等于一个整数自乘的积。例如，1、4、9 和 16 都是完全平方数，而 3 和 11 不是。
	示例 1：
	输入：n = 12
	输出：3
	解释：12 = 4 + 4 + 4

	示例 2：
	输入：n = 13
	输出：2
	解释：13 = 4 + 9
	*/
	int numSquares(int n) 
	{
		//创建一个大小为 n + 1 的数组f，用来存储从0 到n 的每个数字的最优解。
		vector<int> dp(n + 1);
		//从1到n，逐步计算每个i的最优解
		for (int i = 1; i <= n; i++)
		{
			int curr = n+1;
			//从1 开始枚举所有小于等于 根号i 的完全平方数 j²
			for (int j = 1; j * j <= i; j++)
			{
				//当前数字 i 减去j²后的最优解
				curr = min(curr, dp[i - j * j]);
			}
			dp[i] = curr + 1;//当前数字的最优解是 其余部分的最优解加上当前平方数。
		}
		return dp[n];
	}

	//零钱兑换 - 322
	/*
	给你一个整数数组 coins ，表示不同面额的硬币；以及一个整数 amount ，表示总金额。
	计算并返回可以凑成总金额所需的 最少的硬币个数 。如果没有任何一种硬币组合能组成总金额，返回 -1 。
	你可以认为每种硬币的数量是无限的。
	示例 1：
	输入：coins = [1, 2, 5], amount = 11
	输出：3
	解释：11 = 5 + 5 + 1

	示例 2：
	输入：coins = [2], amount = 3
	输出：-1

	示例 3：
	输入：coins = [1], amount = 0
	输出：0
	*/
	int coinChange(vector<int>& coins, int amount) 
	{
		//初始化动态规划数组
		int n = coins.size();
		vector<int> dp(amount + 1);
		//遍历所有金额
		//**外层循环：**从金额1 遍历到amount，逐步计算每个金额的最优解。
		for (int i = 1; i <= amount; i++)
		{
			int curr = amount + 1;
			//**内层循环：**遍历所有硬币面额coins[j]：
			for (int j = 0; j < (int)coins.size(); j++)
			{
				if (coins[j] <= i)
				{
					//当前金额减去硬币面额后的最优解，再加上当前硬币。
					curr = min(curr, dp[i - coins[j]]);
				}
			}
			dp[i] = curr + 1;
		}
		return dp[amount] > amount ? -1 : dp[amount];
	}

	//单词拆分 - 139
	/*
	给你一个字符串 s 和一个字符串列表 wordDict 作为字典。
	如果可以利用字典中出现的一个或多个单词拼接出 s 则返回 true。
	注意：不要求字典中出现的单词全部都使用，并且字典中的单词可以重复使用。
	示例 1：
	输入: s = "leetcode", wordDict = ["leet", "code"]
	输出: true
	解释: 返回 true 因为 "leetcode" 可以由 "leet" 和 "code" 拼接成。

	示例 2：
	输入: s = "applepenapple", wordDict = ["apple", "pen"]
	输出: true
	解释: 返回 true 因为 "applepenapple" 可以由 "apple" "pen" "apple" 拼接成。
		 注意，你可以重复使用字典中的单词。

	示例 3：
	输入: s = "catsandog", wordDict = ["cats", "dog", "sand", "and", "cat"]
	输出: false
	*/
	bool wordBreak(string s, vector<string>& wordDict) 
	{
		//用 unordered_set 存储字典中的单词，方便快速查找（时间复杂度为 O(1)）。
		int n = s.size();
		unordered_set<string> st;
		for (auto& word : wordDict)
		{
			st.insert(word);
		}
		//初始化动态规划数组 - 初始值为 false
		vector<bool>dp(n + 1);
		dp[0] = true;//表示空字符串可以被拆分。
		//遍历字符串并更新状态
		//遍历字符串 s 的每个位置i（从 1 到s.size()），计算前i 个字符是否可以拆分。
		for (int i = 1; i <= s.size(); i++)
		{
			//遍历j，将字符串 s 拆分为两部分：
			for (int j = 0; j < i; j++)
			{
				//前半部分[0,j-1]，即dp[j] ；
				//后半部分[j,i-1],检查是否在字典中
				if (dp[j] && st.find(s.substr(j, i - j)) != st.end())
				{
					dp[i] = true;
					break;
				}
			}
		}
		return dp[n];
	}


	//最长递增子序列 - 300
	/*
	给你一个整数数组 nums ，找到其中最长严格递增子序列的长度。
	子序列 是由数组派生而来的序列，删除（或不删除）数组中的元素而不改变其余元素的顺序。
	例如，[3,6,2,7] 是数组 [0,3,1,6,2,2,7] 的
	子序列
	示例 1：
	输入：nums = [10,9,2,5,3,7,101,18]
	输出：4
	解释：最长递增子序列是 [2,3,7,101]，因此长度为 4 。

	示例 2：
	输入：nums = [0,1,0,3,2,3]
	输出：4

	示例 3：
	输入：nums = [7,7,7,7,7,7,7]
	输出：1
	*/
	int lengthOfLIS(vector<int>& nums) 
	{
		int n = nums.size();
		if (n == 0)
		{
			return 0;
		}
		vector<int> dp(n, 0);
		// 动态规划
		for (int i = 0; i < n; i++)
		{
			dp[i] = 1;// 每个元素至少是长度为1的递增子序列,表示当前元素单独成序列
			//检查之前的每个元素nums[j]
			for (int j = 0; j < i; j++)
			{
				if (nums[j] < nums[i])
				{
					dp[i] = max(dp[i], dp[j] + 1);
				}
			}
		}
		//遍历 dp 数组，找到最长递增子序列的长度并返回。
		return *max_element(dp.begin(), dp.end());
	}


	//乘积最大子数组 - 152
	/*
	给你一个整数数组 nums ，请你找出数组中乘积最大的非空连续
	子数组
	（该子数组中至少包含一个数字），并返回该子数组所对应的乘积。
	测试用例的答案是一个 32-位 整数。
	示例 1:
	输入: nums = [2,3,-2,4]
	输出: 6
	解释: 子数组 [2,3] 有最大乘积 6。

	示例 2:
	输入: nums = [-2,0,-1]
	输出: 0
	解释: 结果不能为 2, 因为 [-2,-1] 不是子数组。
	*/
	int maxProduct(vector<int>& nums) 
	{
		int n = nums.size();
		//初始值都为 nums 的值。maxF[i] 和 minF[i] 分别跟踪每一位置的最大和最小乘积
		//vector<long> maxF(nums.begin(), nums.end());
		//vector<long> minF(nums.begin(), nums.end());

		vector<long>dp_min(n);
		vector<long>dp_max(n);
		dp_max[0] = dp_min[0] = nums[0];
		//动态规划递推
		for (int i = 1; i < nums.size(); i++)
		{
			/*
			①maxF[i - 1] * nums[i] ： 将当前元素接在之前的最大子数组后面
			②(long)nums[i] ： 当前元素自己单独成一段。
			③minF[i - 1] * nums[i] ： 当前元素接在之前的最小子数组后面（负负得正）
			*/
			dp_max[i] = max((long)nums[i], max(nums[i] * dp_min[i - 1], nums[i] * dp_max[i - 1]));
			/*
			①minF[i - 1] * nums[i] ： 将当前元素接在之前的最小子数组后面。
			②(long)nums[i] ： 当前元素自己单独成一段。
			③maxF[i - 1] * nums[i] ： 当前元素接在之前的最大子数组后面（正数转为负数）
			*/
			dp_min[i] = min((long)nums[i], min(nums[i] * dp_min[i - 1], nums[i] * dp_max[i - 1]));

			//修正极小值问题 - 防止由于溢出导致的无效值，确保 minF[i] 不低于整数下限。
			if (dp_min[i] < INT_MIN)
			{
				dp_min[i] = nums[i];
			}
		}
		return *max_element(dp_max.begin(), dp_max.end());
	}

	//分割等和子集 - 416
	/*
	给你一个 只包含正整数 的 非空 数组 nums 。请你判断是否可以将这个数组分割成两个子集，使得两个子集的元素和相等。
	示例 1：
	输入：nums = [1,5,11,5]
	输出：true
	解释：数组可以分割成 [1, 5, 5] 和 [11] 。

	示例 2：
	输入：nums = [1,2,3,5]
	输出：false
	解释：数组不能分割成两个元素和相等的子集。
	*/
	bool canPartition(vector<int>& nums)
	{
		//预处理
		int n = nums.size();
		if (n < 2)return false;
		//计算数组的总和 sum
		int sum = accumulate(nums.begin(), nums.end(), 0);
		/*
		sum & 1 是位运算的写法，用于判断 sum 的最低位是否为 1
		在二进制中，偶数的最低位是 0，而奇数的最低位是 1。
		例如：
		偶数 6 的二进制是 110，最低位为 0。
		奇数 7 的二进制是 111，最低位为 1。
		*/
		if (sum % 2 == 1) return false;
		int target = sum / 2;// 目标和 target 为 sum / 2。
		int maxNum = *max_element(nums.begin(), nums.end());
		if (maxNum > target)return false;

		vector<int> dp(target + 1, 0);
		dp[0] = true;
		for (int i = 0; i < n; i++)
		{
			int num = nums[i];
			//这里使用的是 从后向前 的遍历方式，避免使用同一个元素多次。
			for (int j = target; j >= num; --j)
			{
				if (dp[j - num])
				{
					dp[j] = true;
				}
			}
		}
		return dp[target];
	}


	//最长有效括号 - 32
	/*
	给你一个只包含 '(' 和 ')' 的字符串，找出最长有效（格式正确且连续）括号
	子串的长度。
	示例 1：
	输入：s = "(()"
	输出：2
	解释：最长有效括号子串是 "()"

	示例 2：
	输入：s = ")()())"
	输出：4
	解释：最长有效括号子串是 "()()"

	示例 3：
	输入：s = ""
	输出：0
	*/
	int longestValidParentheses(string s) 
	{
		int ans = 0;
		int n = s.length();
		// dp 数组初始化为 0
		vector<int> dp(n, 0);
		// 遍历字符串，从第 2 个字符开始（i = 1）
		for (int i = 1; i < n; i++)
		{
			// 只有当 s[i] 为 ')' 时，才有可能更新 dp[i]
			if (s[i] == ')')
			{
				// **情况1**: 当前 ')' 与前一个 '(' 直接配对
				if (s[i - 1] == '(')
				{
					//如果 i >= 2，需要加上前面的有效括号长度 dp[i-2]。否则仅计 2。
					dp[i] = (i >= 2 ? dp[i - 2] : 0) + 2;
				}
				// **情况2**: 嵌套或扩展 - 当前 ')' 与更前面的 '(' 配对
				else if(i - dp[i - 1]>0 && s[i - dp[i - 1] -1] == '(')
				{
					/*
					当前的有效括号长度是：
					dp[i-1]（前一部分的有效括号长度）
					dp[i - dp[i - 1] - 2]（前一部分之前的有效括号长度，若存在）
					再加上新配对的长度 2。
					*/
					dp[i] = dp[i - 1] + ((i - dp[i - 1]) >= 2 ? dp[i - dp[i - 1] - 2] : 0) + 2;
				}
				ans = max(ans, dp[i]);
			}
		}
		return ans;
	}

};


////*******************************************   多堆动态规划     ********************************************////
class Solution_DP_Heaps
{
public:
	//不同路径 - 62
	/*
	一个机器人位于一个 m x n 网格的左上角 （起始点在下图中标记为 “Start” ）。
	机器人每次只能向下或者向右移动一步。机器人试图达到网格的右下角（在下图中标记为 “Finish” ）。
	问总共有多少条不同的路径？
	示例 1：
	输入：m = 3, n = 7
	输出：28

	示例 2：
	输入：m = 3, n = 2
	输出：3
	解释：
	从左上角开始，总共有 3 条路径可以到达右下角。
	1. 向右 -> 向下 -> 向下
	2. 向下 -> 向下 -> 向右
	3. 向下 -> 向右 -> 向下

	示例 3：
	输入：m = 7, n = 3
	输出：28

	示例 4：
	输入：m = 3, n = 3
	输出：6
	*/
	int uniquePaths(int m, int n) 
	{
		vector<vector<int>> dp(m, vector<int>(n));
		for (int i = 0; i < m; i++)
		{
			dp[i][0] = 1;
		}
		for (int j = 0; j < n; j++)
		{
			dp[0][j] = 1;
		}
		for (int i = 1; i < m; i++)
		{
			for (int j = 1; j < n; j++)
			{
				dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
			}
		}
		return dp[m - 1][n - 1];
	}

	//最小路径和 - 64
	/*
	给定一个包含非负整数的 m x n 网格 grid ，请找出一条从左上角到右下角的路径，使得路径上的数字总和为最小。
	说明：每次只能向下或者向右移动一步。
	示例 1：
	输入：grid = [[1,3,1],[1,5,1],[4,2,1]]
	输出：7
	解释：因为路径 1→3→1→1→1 的总和最小。

	示例 2：
	输入：grid = [[1,2,3],[4,5,6]]
	输出：12
	*/
	int minPathSum(vector<vector<int>>& grid) 
	{
		//初始化动态规划数组
		int m = grid.size();
		int n = grid[0].size();
		vector<vector<int>> dp(m, vector<int>(n));
		dp[0][0] = grid[0][0];
		//初始化第一列
		for (int i = 1; i < m; i++)
		{
			dp[i][0] = dp[i - 1][0] + grid[i][0];
		}
		// 初始化第一行
		for (int j = 1; j < n; j++)
		{
			dp[0][j] = dp[0][j - 1] + grid[0][j];
		}
		//填充动态规划数组
		for (int i = 1; i < m; i++)
		{
			for (int j = 1; j < n; j++)
			{
				dp[i][j] = min(dp[i - 1][j], dp[i][j - 1]) + grid[i][j];
			}
		}
		return dp[m - 1][n - 1];
	}


	//最长回文子串 - 5
	/*
	给你一个字符串 s，找到 s 中最长的回文子串
	示例 1：
	输入：s = "babad"
	输出："bab"
	解释："aba" 同样是符合题意的答案。

	示例 2：
	输入：s = "cbbd"
	输出："bb"
	*/
	string longestPalindrome(string s) 
	{
		//1. 特殊情况处理
		int n = s.size();
		if (n < 2)
		{
			return s;
		}
		//2. 定义和初始化动态规划表
		int maxLen = 1;// 最大回文子串的长度
		int begin = 0;// 最大回文子串的起始位置
		vector<vector<int>> dp(n, vector<int>(n));
		for (int i = 0; i < n; i++)
		{
			dp[i][i] = true; // 单个字符一定是回文
		}
		//3. 枚举子串长度
		//l 表示当前子串的长度，从 2 开始遍历。
		/*
		如果我们首先按左边界 i 遍历所有子串，再枚举子串的长度 l，则会出现一种情况：
		对于每个固定的 i，我们尝试检查所有长度的子串，
		这会导致同一个起始点 i 被多次计算，而不是按照子串的长度从小到大的顺序逐个处理。
		*/
		for (int l = 2; l <= n; l++)
		{
			//4. 枚举左边界
			for (int i = 0; i < n; i++)
			{
				// 右边界索引的计算公式。
				int j = l + i - 1;
				// 如果右边界越界，跳出当前循环,开始处理下一子串长度。
				if (j >= n)
				{
					break;
				}
				//5. 判断子串是否是回文
				if (s[i] != s[j])
				{
					// 如果左右字符不相等，则子串不是回文
					dp[i][j] = false;
				}
				else
				{
					if (j - i < 3)
					{
						// 如果子串长度小于等于 3，则一定是回文。例如 "aa"、"aba"。
						dp[i][j] = true;
					}
					else
					{
						// 否则由内部子串决定
						dp[i][j] = dp[i + 1][j - 1];
					}
				}
				//6. 更新最长回文子串的信息
				if (dp[i][j] && j - i + 1 > maxLen)
				{
					maxLen = l;
					begin = i;
				}
			}
		}
		return s.substr(begin, maxLen);
	}

	//最长公共子序列 - 1143
	/*
	给定两个字符串 text1 和 text2，返回这两个字符串的最长 公共子序列 的长度。
	如果不存在 公共子序列 ，返回 0 。
	一个字符串的 子序列 是指这样一个新的字符串：
	它是由原字符串在不改变字符的相对顺序的情况下删除某些字符（也可以不删除任何字符）后组成的新字符串。
	例如，"ace" 是 "abcde" 的子序列，但 "aec" 不是 "abcde" 的子序列。
	两个字符串的 公共子序列 是这两个字符串所共同拥有的子序列。
	示例 1：
	输入：text1 = "abcde", text2 = "ace"
	输出：3
	解释：最长公共子序列是 "ace" ，它的长度为 3 。

	示例 2：
	输入：text1 = "abc", text2 = "abc"
	输出：3
	解释：最长公共子序列是 "abc" ，它的长度为 3 。

	示例 3：
	输入：text1 = "abc", text2 = "def"
	输出：0
	解释：两个字符串没有公共子序列，返回 0 。
	*/
	int longestCommonSubsequence(string text1, string text2) 
	{
		//1 定义动态规划数组
		int m = text1.size();
		int n = text2.size();
		//dp[i][j] 表示： text1[0..i-1] 和 text2[0..j-1] 的最长公共子序列长度
		vector<vector<int>> dp(m + 1, vector<int>(n + 1));
		//2 遍历字符串，填充 dp 数组
		for (int i = 1; i <= m; i++)
		{
			char c1 = text1[i-1];
			for (int j = 1; j <= n; j++)
			{
				char c2 = text2[j - 1];
				if (c1 == c2)
				{
					//如果 c1 == c2，说明这两个字符可以贡献一个公共子序列
					dp[i][j] = dp[i - 1][j - 1] + 1;
				}
				else
				{	// 如果 c1 != c2，说明这两个字符不匹配，需要从以下两种选择中取最大值
					dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
				}
			}
		}
		return dp[m][n];
	}

	//编辑距离 - 72
	/*
	给你两个单词 word1 和 word2， 请返回将 word1 转换成 word2 所使用的最少操作数  。
	你可以对一个单词进行如下三种操作：
	插入一个字符
	删除一个字符
	替换一个字符
	示例 1：
	输入：word1 = "horse", word2 = "ros"
	输出：3
	解释：
	horse -> rorse (将 'h' 替换为 'r')
	rorse -> rose (删除 'r')
	rose -> ros (删除 'e')

	示例 2：
	输入：word1 = "intention", word2 = "execution"
	输出：5
	解释：
	intention -> inention (删除 't')
	inention -> enention (将 'i' 替换为 'e')
	enention -> exention (将 'n' 替换为 'x')
	exention -> exection (将 'n' 替换为 'c')
	exection -> execution (插入 'u')
	*/
	int minDistance(string word1, string word2) 
	{
		int n = word1.length();
		int m = word2.length();
		//如果一个字符串为空串，返回另一个字符串的长度
		if (n * m == 0)
		{
			return n + m;
		}
		// 初始化 DP 数组
		vector<vector<int>> dp(n + 1, vector<int>(m + 1));
		// 边界状态初始化
		for (int i = 0; i < n + 1; i++)
		{
			// 将 word1[0..i-1] 转为空字符串的操作数
			dp[i][0] = i;
		}
		for (int j = 0; j < m + 1; j++)
		{
			// 将空字符串转为 word2[0..j-1] 的操作数
			dp[0][j] = j;
		}
		// 填充 DP 数组 - 我们用 D[i][j] 表示 A 的前 i 个字母和 B 的前 j 个字母之间的编辑距离。
		for (int i = 1; i < n + 1; i++)
		{
			for (int j = 1; j < m + 1; j++)
			{
				// 计算三个操作的最小值
				int left = dp[i - 1][j] + 1;// 删除操作
				int down = dp[i][j - 1] + 1;// 插入操作
				int left_down = dp[i - 1][j - 1];// 替换操作
				if (word1[i - 1] != word2[j - 1])
				{
					// 如果字符不同，增加替换操作
					left_down += 1;
				}
				// 取三者最小值
				dp[i][j] = min(left, min(down, left_down));
			}
		}
		// 返回最终的编辑距离
		return dp[n][m];
	}
};


////*******************************************    技巧   ********************************************////
class Solution_Skills
{
public:
	//只出现一次的数字 - 136
	/*
	给你一个 非空 整数数组 nums ，除了某个元素只出现一次以外，其余每个元素均出现两次。
	找出那个只出现了一次的元素。
	你必须设计并实现线性时间复杂度的算法来解决此问题，且该算法只使用常量额外空间。
	示例 1 ：
	输入：nums = [2,2,1]
	输出：1

	示例 2 ：
	输入：nums = [4,1,2,1,2]
	输出：4

	示例 3 ：
	输入：nums = [1]
	输出：1
	*/
	int singleNumber(vector<int>& nums) 
	{
		int ans = 0;
		for (auto e : nums)
		{
			// 将每个元素与 ret 进行异或操作 - 异或会保留只出现一次的那个数字。
			/*
			异或：异1，同0
			对 5 和 2 进行异或运算（5 ⊕ 2）的步骤如下：
			  0101  (5)
			⊕ 0010  (2)
			--------
			  0111  (7)
			第1位：0 ⊕ 0 = 0
			第2位：1 ⊕ 0 = 1
			第3位：0 ⊕ 1 = 1
			第4位：1 ⊕ 0 = 1
			*/
			ans ^= e;
		}
		return ans;
	}


	//多数元素 - 169
	/*
	给定一个大小为 n 的数组 nums ，返回其中的多数元素。多数元素是指在数组中出现次数 大于 ⌊ n/2 ⌋ 的元素。
	你可以假设数组是非空的，并且给定的数组总是存在多数元素。

	示例 1：
	输入：nums = [3,2,3]
	输出：3

	示例 2：
	输入：nums = [2,2,1,1,1,2,2]
	输出：2
	*/
	int majorityElement(vector<int>& nums) 
	{
		//定义变量
		unordered_map<int, int> counts;//用于存储每个元素在数组中出现的次数
		int ans = 0;//存储当前找到的众数，初始设为 0
		int cnt = 0;//记录当前出现次数最多的元素的出现次数，初始设为 
		//遍历数组并统计元素出现次数
		for (int num : nums)
		{
			++counts[num];
			if (counts[num] > cnt)
			{
				ans = num;
				cnt = counts[num];
			}
		}
		return ans;
	}

	//颜色分类 - 75
	/*
	给定一个包含红色、白色和蓝色、共 n 个元素的数组 nums ，
	原地 对它们进行排序，使得相同颜色的元素相邻，并按照红色、白色、蓝色顺序排列。
	我们使用整数 0、 1 和 2 分别表示红色、白色和蓝色。
	必须在不使用库内置的 sort 函数的情况下解决这个问题。
	示例 1：
	输入：nums = [2,0,2,1,1,0]
	输出：[0,0,1,1,2,2]

	示例 2：
	输入：nums = [2,0,1]
	输出：[0,1,2]
	*/
	void sortColors(vector<int>& nums) 
	{
		int n = nums.size();
		int ptr = 0;
		for (int i = 0; i < n; i++)
		{
			if (nums[i] == 0)
			{
				swap(nums[i], nums[ptr]);
				ptr++;
			}
		}
		for (int i = ptr; i < n; i++)
		{
			if (nums[i] == 1)
			{
				swap(nums[i], nums[ptr]);
				ptr++;
			}
		}
	}
	/*
	输入：
	{2, 0, 2, 1, 1, 0}
	运行解析：
	第一遍遍历时：
	交换第一个 0 和第一个 2，nums 变为 {0, 0, 2, 1, 1, 2}，ptr 变为 1。
	第二次遍历时，nums 变为 {0, 0, 1, 1, 2, 2}，ptr 变为 3。
	第二遍遍历时：
	交换 1 和 2，nums 变为 {0, 0, 1, 1, 2, 2}。
	*/


	//下一个排列 - 31
	/*
	整数数组的一个 排列  就是将其所有成员以序列或线性顺序排列。
	例如，arr = [1,2,3] ，以下这些都可以视作 arr 的排列：[1,2,3]、[1,3,2]、[3,1,2]、[2,3,1] 。
	整数数组的 下一个排列 是指其整数的下一个字典序更大的排列。
	更正式地，如果数组的所有排列根据其字典顺序从小到大排列在一个容器中，
	那么数组的 下一个排列 就是在这个有序容器中排在它后面的那个排列。
	如果不存在下一个更大的排列，那么这个数组必须重排为字典序最小的排列（即，其元素按升序排列）。
	例如，arr = [1,2,3] 的下一个排列是 [1,3,2] 。
	类似地，arr = [2,3,1] 的下一个排列是 [3,1,2] 。
	而 arr = [3,2,1] 的下一个排列是 [1,2,3] ，因为 [3,2,1] 不存在一个字典序更大的排列。
	给你一个整数数组 nums ，找出 nums 的下一个排列。
	必须 原地 修改，只允许使用额外常数空间。

	示例 1：
	输入：nums = [1,2,3]
	输出：[1,3,2]

	示例 2：
	输入：nums = [3,2,1]
	输出：[1,2,3]

	示例 3：
	输入：nums = [1,1,5]
	输出：[1,5,1]
	*/
	void nextPermutation(vector<int>& nums) 
	{
		//1. 变量初始化
		//i 是从倒数第二个元素开始，遍历整个数组，查找 第一个递减的元素。
		//因为要确保找到一个元素，它的后面存在一个更大的元素，才能进行交换，最终得到下一个排列。
		int i = nums.size() - 2;
		//2. 寻找第一个递减的元素
		/*
		这个 while 循环的目的是从右向左扫描，找到 第一个不满足递减关系的元素。
		换句话说，找到 一个比后面元素小的元素。
		这个元素就是需要调整的地方，找到了之后，我们就可以继续找到合适的元素来交换，形成下一个字典序排列。
		*/
		while (i >= 0 && nums[i] >= nums[i + 1])
		{
			i--;
		}
		//3. 检查是否已经是最大排列
		if (i >= 0)
		{
			//如果 i >= 0，说明存在一个位置 i，它的元素 nums[i] 小于 nums[i + 1]，我们可以继续执行交换步骤。
			int j = nums.size() - 1;
			while (j >= 0 && nums[i] >= nums[j])
			{
				j--;
			}
			swap(nums[i], nums[j]);
		}
		//4. 反转数组后半部分
		reverse(nums.begin() + i + 1, nums.end());
	}

	//寻找重复数 - 287
	/*
	给定一个包含 n + 1 个整数的数组 nums ，其数字都在 [1, n] 范围内（包括 1 和 n），可知至少存在一个重复的整数。
	假设 nums 只有 一个重复的整数 ，返回 这个重复的数 。
	你设计的解决方案必须 不修改 数组 nums 且只用常量级 O(1) 的额外空间。
	示例 1：
	输入：nums = [1,3,4,2,2]
	输出：2

	示例 2：
	输入：nums = [3,1,3,4,2]
	输出：3

	示例 3 :
	输入：nums = [3,3,3,3,3]
	输出：3
	*/
	int findDuplicate(vector<int>& nums) 
	{
		//步骤 1：初始化指针
		int slow = 0;
		int fast = 0;
		//步骤 2：寻找相遇点
		//由于数组中必定存在环（重复数字会导致环），当慢指针和快指针相遇时，表示它们已经进入了环。
		do
		{
			slow = nums[slow];// 慢指针，每次走一步
			fast = nums[nums[fast]];// 快指针，每次走两步
		} while (slow != fast);// 如果两个指针相遇，说明找到了环
		//步骤 3：找环的入口点
		/*
		当慢指针和快指针相遇时，慢指针并不一定在环的入口点，我们将慢指针重新设置为数组的起点（slow = 0）。
		然后，慢指针和快指针都每次走一步，直到它们再次相遇。此时，它们相遇的位置就是环的入口，也就是重复数字的位置。
		*/
		slow = 0; // 将慢指针重新放回起点
		while (slow != fast)// 找到环的入口
		{
			slow = nums[slow];// 慢指针每次走一步
			fast = nums[fast];// 快指针每次走一步
		}
		return slow;// 找到环的入口点，即重复数字
	}
};


//单例模式 - 懒汉模式
class Singleton {
public:
	static Singleton& getInstance() {
		static Singleton instance;//局部静态变量，C++11起线程安全
		return instance;
	}
	//禁止拷贝构造和赋值
	Singleton(const Singleton&) = delete;
	Singleton& operator=(const Singleton&) = delete;

private:
	Singleton() {};//构造函数私有
};

//单例模式 - 饿汉模式
class Singleton_2 {
public:
	static Singleton_2& getInstance() {
		return instance;
	}
private:
	Singleton_2() {};
	static Singleton_2 instance;
};

//生产者-消费者模型
#include<iostream>
#include<thread>
#include <mutex>
#include<condition_variable>
#include<queue>
#include<chrono>

const int MAX_BUFFER_SIZE = 5;
std::queue<int> buffer;
std::mutex mtx;
std::condition_variable cv_producer;
std::condition_variable cv_consumer;

void producer(int id) {
	int data = 0;
	while (true) {
		std::unique_lock<std::mutex> lock(mtx);
		cv_producer.wait(lock, []() {
			return buffer.size() < MAX_BUFFER_SIZE; });

		buffer.push(data);
		std::cout << "Producter " << id << " producted:" << data++ << endl;

		cv_consumer.notify_one();
		lock.unlock();
		std::this_thread::sleep_for(std::chrono::microseconds(100));
	}
}

void consumer(int id) {
	while (true) {
		std::unique_lock<std::mutex> lock(mtx);
		cv_consumer.wait(lock, []() {
			return !buffer.empty(); });
		
		int item = buffer.front();
		buffer.pop();
		std::cout << "Consumer " << id << " consumed:" << item << endl;

		cv_producer.notify_one();
		lock.unlock();
		std::this_thread::sleep_for(std::chrono::microseconds(150));
	}
}

int main() {
	std::thread p1(producer, 1);
	std::thread p2(producer, 2);
	std::thread c1(consumer, 1);
	std::thread c2(consumer, 2);

	p1.join();
	p2.join();
	c1.join();
	c2.join();
	return 0;
}

//线程池
#include <vector>
#include<thread>
#include<queue>
#include<future>
#include<functional>
#include<stdexcept>
#include<condition_variable>
#include<atomic>
#include<type_traits>



