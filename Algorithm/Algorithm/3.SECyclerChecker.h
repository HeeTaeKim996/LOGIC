#pragma once

#include "1.CycleChecker.h"

enum class LockType : unsigned char
{
	shared,
	exclusive
};

class SECyclerChecker : public CycleChecker
{
public:

	struct HeldLock
	{
		size_t id;
		LockType lockType;
	};

public:
	void pushLock(const char* name, LockType lockType);
	void popLock(const char* name, LockType lockType);
};






void test_SECyclerChecker();