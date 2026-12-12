#include "2.BinaryCycleChecker.h"
#include <stack>
#include <cassert>

using LockGuard = lock_guard<mutex>;

thread_local stack<size_t> threadLockStack;


void BinaryCycleChecker::pushLock(const char* name)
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
	if (threadLockStack.empty() == false)
	{
		size_t preId = threadLockStack.top();
		if (lockId != preId)
		{
			set<size_t>& edges = _edgesHistory[preId];
			if (edges.find(lockId) == edges.end())
			{ 
				// 간선이 없었다면, 간선을 추가하고, 간서간 순환이 있는지 검사
				edges.insert(lockId);
				checkCycle();
			}
		}
	}


	threadLockStack.push(lockId);
}

void BinaryCycleChecker::popLock(const char* name)
{
	LockGuard lockGuard(_mutex);

	assert(threadLockStack.empty() == false);
	
	size_t lockId = _nameToId[name];
	assert(threadLockStack.top() == lockId); // LIFO 를 전제

	threadLockStack.pop();
}

















































void test_binaryCyclerChecker()
{
	char one[] = "one";
	char two[] = "two";
	char three[] = "three";
	char four[] = "four";

	{
		BinaryCycleChecker profiler;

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
		BinaryCycleChecker profiler;

		profiler.pushLock(one);
		profiler.pushLock(two);
		profiler.pushLock(three);

		profiler.pushLock(one);
		printf("이게 출력되면 오류\n");
	}


}
