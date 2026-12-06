#include "3.DeadLockProfiler.h"
#include <cassert>

using LockGuard = lock_guard<mutex>;

void DeadLockProfiler::pushLock(const char* name)
{
	LockGuard lockGuard(_mutex);

	size_t lockId;

	auto findIt = _nameToId.find(name);
	if (findIt == _nameToId.end())
	{
		lockId = _nameToId.size();
		_nameToId[name] = lockId;
		_idToName[lockId] = name;
	}
	else
	{
		lockId = _nameToId[name];
	}


	// 락이 이미 잡혀있다면
	if (_lockStack.empty() == false)
	{
		size_t preId = _lockStack.top();
		if (lockId != preId)
		{
			set<size_t>& edges = _edgesHistory[preId];
			if (edges.find(lockId) == edges.end())
			{ // 간선이 없었다면, 간선을 추가하고, 간서간 순환이 있는지 검사
				edges.insert(lockId);
				checkCycle();
			}
		}
	}


	_lockStack.push(lockId);
}

void DeadLockProfiler::popLock(const char* name)
{
	LockGuard lockGuard(_mutex);

	assert(_lockStack.empty() == false);
	
	size_t lockId = _nameToId[name];
	assert(_lockStack.top() == lockId); // LIFO 를 전제

	_lockStack.pop();
}

void DeadLockProfiler::checkCycle()
{
	const size_t lockCount = _nameToId.size();

	CheckInfos infos;
	infos.states = vector<State>(lockCount);
	infos.parent = vector<size_t>(lockCount, -1);


	for (int i = 0; i < lockCount; ++i)
	{
		if (infos.states[i] == State::ready)
		{
			infos.states[i] = State::running;
			dfs(i, infos);
		}
	}
}

void DeadLockProfiler::dfs(size_t here, CheckInfos& inf)
{
	auto findIt = _edgesHistory.find(here);

	if (findIt == _edgesHistory.end())
	{
		// 종점 노드라면, 순환이 없다 판단하고 즉시 종료
		inf.states[here] = State::finished;
		return;
	}


	set<size_t>& edges = findIt->second;
	for (size_t there : edges)
	{
		if (inf.states[there] == State::ready)
		{
			// 검사가 시작되지 않은 노드라면, 검사 (dfs) 
			inf.states[there] = State::running;
			inf.parent[there] = here;
			dfs(there, inf);
			continue;
		}


		// 이미 순환이 없다고 검사된 노드.
		// 위 종단노드 처리 또는 
		// 아래 inf.states[here] = State::finished 가 처리된 노드로,
		// 이미 순환이 없다고 판단된 노드이기에, 검사 생략 가능
		if (inf.states[there] == State::finished) continue;

		


		// 여기까지 왔다면, inf.states[there] == State::running 이므로, 
		// 확정적으로 순환 발생
		printf("데드락 확인 : \n");
		printf("%s -> %s\n", _idToName[here], _idToName[there]);
		size_t now = here;
		while (1)
		{
			printf("%s -> %s\n", _idToName[inf.parent[now]], _idToName[now]);
			now = inf.parent[now];

			if (now == there) break;
		}
		assert(0);
	}

	inf.states[here] = State::finished; 
	// 자손 노드들이 종료됨. 자신도 종료 (순환 없음 확인)
}
















































void test_deadkLockProfiler()
{
	char one[] = "one";
	char two[] = "two";
	char three[] = "three";
	char four[] = "four";

	{
		DeadLockProfiler profiler;

		profiler.pushLock(one);
		profiler.pushLock(two);
		profiler.pushLock(three);

		profiler.popLock(three);
		profiler.popLock(two);
		profiler.popLock(one);

		profiler.pushLock(four);
		profiler.pushLock(one);

		printf("첫번째 케이스 사이클 없음 확인\n");
	}

	{
		DeadLockProfiler profiler;

		profiler.pushLock(one);
		profiler.pushLock(two);
		profiler.pushLock(three);

		profiler.pushLock(one);
		printf("이게 출력되면 오류\n");
	}


}
