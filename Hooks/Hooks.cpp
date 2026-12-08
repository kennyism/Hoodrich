#include <algorithm>
#include "Hooks.h"

#include "CreateMove/CreateMove.h"
#include "LuaInterface/LuaInterface.h"
#include "VAudioSpeex/VAudio.h"
#include "MakeLuaNULLEntity/MakeLuaNULLEntity.h"
#include "CL_Move/CL_Move.h"
#include "AccumulateTime/AccumulateTime.h"
#include "OverrideView/OverrideView.h"
#include "GetClientInterp/GetClientInterp.h"
#include "AspectRatio/AspectRatio.h"
#include "DispatchEffect/DispatchEffect.h"
#include "SendNetMsg/SendNetMsg.h"
#include "FrameStageNotify/FrameStageNotify.h"
#include "SwapBuffers/SwapBuffers.h"
#include "lj_str_new/lj_str_new.h"
#include "GetViewModelFOV/GetVMFOV.h"
#include "LuaError/LuaError.h"
#include "GamemodeCall/GamemodeCall.h"
#include "../SE/SE.h"

bool Hooks::Create() {
	if (MH_Initialize() != MH_OK)
		return false;

	this->m_vList.reserve(16);
    this->m_vList.push_back(new CreateMove());
	this->m_vList.push_back(new LuaInterface());
	this->m_vList.push_back(new VAudio());
	this->m_vList.push_back(new MakeLuaNULLEntity());
	this->m_vList.push_back(new CL_Move());
	this->m_vList.push_back(new AccumulateTime());
	this->m_vList.push_back(new OverrideView());
	this->m_vList.push_back(new GetVMFOV());
	this->m_vList.push_back(new AspectRatio());
	this->m_vList.push_back(new GetClientInterp());
	this->m_vList.push_back(new DispatchEffect());
	this->m_vList.push_back(new SendNetMsg());
	this->m_vList.push_back(new FrameStageNotify());
	this->m_vList.push_back(new SwapBuffer());
	this->m_vList.push_back(new LJStrNew());
	this->m_vList.push_back(new LuaError());
	this->m_vList.push_back(new GamemodeCall());


	for (Hook* pCur : this->m_vList)
		pCur->Create();

	MH_EnableHook(MH_ALL_HOOKS);

	return true;
}

void Hooks::Destroy() {
	MH_DisableHook(MH_ALL_HOOKS);

	for (Hook* pCur : this->m_vList) {
		pCur->Destroy();

		delete pCur;
	}

	this->m_vList.clear();
	MH_RemoveHook(MH_ALL_HOOKS);
	MH_Uninitialize();
}
