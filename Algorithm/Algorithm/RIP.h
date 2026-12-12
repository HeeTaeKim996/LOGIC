#pragma once
#include <map>
#include <vector>
#include <string>
#include <cmath>


using namespace std;

// 이해를 위해 RIP 를 코드로 모방해봤다. 세부 구현은 부족하다. 

// 벨만 포드의 '모든 노드가 주기적으로 인근 노드와 상호작영하여 테이블을 업데이트 한다' 
// 만 따오고, 세부 구현은 많이 다르다.

namespace rip 
{

#define MAX_HOP 16

	struct Router;


	struct Forwarding
	{
		Router* next;
		int cost;
	};

	
	struct Router
	{
		
		Router(string inName)
		{
			name = inName;
			table[this] = { nullptr, 0 };
		}

		string name;
		map<Router*, Forwarding> table;
		vector<Router*> nexts;
		


		void updateTable(Router* from, const map<Router*, Forwarding> oTable)
		{
			for (const auto& [dest, cost] : oTable)
			{
				int newCost = min(cost.cost + 1, MAX_HOP);

				auto it = table.find(dest);
				if (it == table.end())
				{
					table[dest] = {from , newCost };
				}
				else if (it->second.next == from) 
					// 링크 상태 변경으로 cost 가 증가하는 경우를 고려해,
					// 기존 테이블의 next 가 from 이었다면(기존 최소비용 루트였다면), 
					// cost 가 늘어나도 무조건 반영
				{
					it->second.cost = newCost;
				}
				else if (newCost < it->second.cost)
				{
					it->second = { from, newCost };
				}
			}
		}

		void sendTable()
		{
			for (Router* next : nexts)
			{
				next->updateTable(this, table);
			}
		}
	};


	Router** routers;

	void link(int a, int b)
	{
		routers[a]->nexts.push_back(routers[b]);
		routers[b]->nexts.push_back(routers[a]);
	}


#include <cstdlib>
	void test_RIP()
	{
		// 링크 환경 준비
		int n = 5;
		
		routers = (Router**)malloc(sizeof(Router*) * n);
		for (int i = 0; i < n; ++i)
		{
			routers[i] = new Router(to_string(i));
		}

		link(0, 1);
		link(1, 2);
		link(1, 3);
		link(3, 4);


		// 포워딩 테이블 업데이트 ( 실전에는 비동기로 라우터가 각각 업데이트 )
		for (int i = 0; i < n; ++i)
		{
			for (int j = 0; j < n; ++j)
			{
				routers[j]->sendTable();
			}
		}


		// 포워딩 테이블 결과 출력
		for (int i = 0; i < n; ++i)
		{
			printf("%d :\n", i);

			Router* router = routers[i];
			for (const auto& [dest, cost] : router->table)
			{
				printf("%s : %s : %d\n", 
					dest == nullptr ? "-" : dest->name.c_str(), 
					cost.next == nullptr ? "-" : cost.next->name.c_str(), 
					cost.cost);
			}
			printf("\n");
		}

	}
}



