#include "3.SECyclerChecker.h"
#include <cassert>
#include <vector>


using LockGuard = lock_guard<mutex>;

thread_local vector<SECyclerChecker::HeldLock> threadLockVector;



void SECyclerChecker::pushLock(const char* name, LockType lockType)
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

	bool added = false;

	for (int i = 0; i < threadLockVector.size(); ++i)
	{
		const HeldLock& element = threadLockVector[i];

		if (element.id == lockId)
		{
			assert((element.lockType == LockType::shared
				&& lockType == LockType::exclusive) == false);
			// S -> X 승격은 미지원 (이런 경우가 있으려나)
			
			continue;
		}


		if (element.lockType == LockType::shared
			&& lockType == LockType::shared) continue;

		set<size_t>& edges = _edgesHistory[element.id];
		if (edges.find(lockId) == edges.end())
		{
			edges.insert(lockId);
			added = true;
		}
	}

	if (added)
	{
		checkCycle();
	}

	threadLockVector.push_back({ lockId, lockType });
}


void SECyclerChecker::popLock(const char* name, LockType lockType)
{
	LockGuard lockGuard(_mutex);

	assert(threadLockVector.empty() == false);

	size_t lockId = _nameToId[name];
	assert(threadLockVector.back().id == lockId
		&& threadLockVector.back().lockType == lockType);

	threadLockVector.pop_back();
}













void test_SECyclerChecker()
{
	char one[] = "one";
	char two[] = "two";
	char three[] = "three";
	char four[] = "four";

	// 케이스 1: R-R 은 잡지 않음
	{
		SECyclerChecker p;

		// Thread 1 순서
		p.pushLock(one, LockType::shared);
		p.pushLock(two, LockType::shared);

		p.popLock(two, LockType::shared);
		p.popLock(one, LockType::shared);

		// Thread 2 순서 (반대)
		p.pushLock(two, LockType::shared);
		p.pushLock(one, LockType::shared);

		p.popLock(one, LockType::shared);
		p.popLock(two, LockType::shared);
		printf("성공 : R-R 역순은 통과해야 함\n");
	}

	// 케이스 2: 하나라도 W면 간선이 생성되어 잡혀야 함
	{
		// T1
		SECyclerChecker p;
		p.pushLock(one, LockType::shared);
		p.pushLock(two, LockType::exclusive);

		p.popLock(two, LockType::exclusive);
		p.popLock(one, LockType::shared);

		// T2
		p.pushLock(two, LockType::shared);
		p.pushLock(one, LockType::exclusive);

		p.popLock(one, LockType::exclusive);
		p.popLock(two, LockType::shared);
		printf("이게 출력되면 오류\n");
	}


}
