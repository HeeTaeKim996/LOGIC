#pragma once


#include <unordered_map>
#include <map>

#include <vector>
#include <set>
#include <mutex>

using namespace std;

class CycleChecker
{
protected:
	enum class State : unsigned char
	{
		ready = 0,
		running,
		finished
	};

	struct CheckInfos
	{
		vector<State> states;
		vector<size_t> parent; // 로그 목적
	};

protected:
	void checkCycle();
	void dfs(size_t here, CheckInfos& infos);


protected:
	mutex _mutex;
	unordered_map<const char*, size_t> _nameToId;
	unordered_map<size_t, const char*> _idToName;

	map<size_t, set<size_t>> _edgesHistory;
};

