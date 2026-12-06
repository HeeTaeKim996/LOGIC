#pragma once


#include <stack>
#include <map>
#include <unordered_map>
#include <vector>
#include <mutex>
#include <set>

using namespace std;




/*
	- 락 사이클이 걸렸는지 확인하는 코드
	- LIFO 로 걸었던 순서의 반대로 락을 해제하는 것을 전제 (_lockStack)
	  ※ FIFO 로 해야 병목이 더 빨리 해제될 거라 생각했는데, LIFO 로 해제해도
	    성능에는 큰 차이가 없다 한다. 실제 락 구현들도 대부분 LIFO 로 한다 함

	- id 별로 다른 id로 향하는 간선(edge) 들을 _edegeHistory 에 기록하여, 
	  간선들간의 순환이 발생하는지 확인
*/








class DeadLockProfiler
{
	enum class State : unsigned char
	{
		ready = 0,
		running,
		finished
	};


	struct CheckInfos
	{
		vector<State> states;
		vector<size_t> parent;
	};

public:
	void pushLock(const char* name);
	void popLock(const char* name);

private:
	void checkCycle();
	void dfs(size_t here, CheckInfos& infos);

private:
	mutex _mutex;
	
	stack<size_t> _lockStack;

	unordered_map<const char*, size_t> _nameToId;
	unordered_map<size_t, const char*> _idToName;

	map<size_t, set<size_t>> _edgesHistory;
};




void test_deadkLockProfiler();