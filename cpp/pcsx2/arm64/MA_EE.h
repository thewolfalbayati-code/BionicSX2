#pragma once

#include "MA_MIPSIV.h"

class CMA_EE : public CMA_MIPSIV
{
public:
	enum COMPILEHINT
	{
		COMPILEHINT_FPU_USE_ACCURATE_ADD_SUB = (1 << 0),
	};

	CMA_EE();
	virtual ~CMA_EE() = default;

protected:
	typedef void (CMA_EE::*InstructionFuncConstant)();

	void SetupReflectionTables();

	static InstructionFuncConstant m_pOpMmi0[0x20];
	static InstructionFuncConstant m_pOpMmi1[0x20];
	static InstructionFuncConstant m_pOpMmi2[0x20];
	static InstructionFuncConstant m_pOpMmi3[0x20];
	static InstructionFuncConstant m_pOpPmfhl[0x20];

	static void ReflOpRdRt(MIPSReflection::INSTRUCTION*, CMIPS*, uint32, uint32, char*, unsigned int);
	static void ReflOpRsImm(MIPSReflection::INSTRUCTION*, CMIPS*, uint32, uint32, char*, unsigned int);

	MIPSReflection::INSTRUCTION m_ReflMmi[64];
	MIPSReflection::INSTRUCTION m_ReflMmi0[32];
	MIPSReflection::INSTRUCTION m_ReflMmi1[32];
	MIPSReflection::INSTRUCTION m_ReflMmi2[32];
	MIPSReflection::INSTRUCTION m_ReflMmi3[32];
	MIPSReflection::INSTRUCTION m_ReflPmfhl[32];

	MIPSReflection::SUBTABLE m_ReflMmiTable;
	MIPSReflection::SUBTABLE m_ReflMmi0Table;
	MIPSReflection::SUBTABLE m_ReflMmi1Table;
	MIPSReflection::SUBTABLE m_ReflMmi2Table;
	MIPSReflection::SUBTABLE m_ReflMmi3Table;
	MIPSReflection::SUBTABLE m_ReflPmfhlTable;

private:
	void PushVector(unsigned int);
	void PullVector(unsigned int);
	size_t GetLoOffset(unsigned int);
	size_t GetHiOffset(unsigned int);

	//General