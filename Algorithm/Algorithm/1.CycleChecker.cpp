#include "1.CycleChecker.h"
#include <cassert>








void CycleChecker::checkCycle()
{
	const size_t lockCount = _nameToId.size();

	CheckInfos infos;
	infos.states = vector<State>(lockCount);
	infos.parent = vector<size_t>(lockCount, -1); // 로그 목적


	for (int i = 0; i < lockCount; ++i)
	{
		if (infos.states[i] == State::ready)
		{
			infos.states[i] = State::running;
			dfs(i, infos);
		}
	}
}



void CycleChecker::dfs(size_t here, CheckInfos& inf)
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