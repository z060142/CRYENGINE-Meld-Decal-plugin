// Follows the C++ plugin template of CRYENGINE 5.7.1 (Templates/cpp/Plugin).
#pragma once

#include <CrySystem/ICryPlugin.h>

//! Engine plugin which adds the Meld Decal component (see CMeldDecalComponent). It changes nothing in the engine.
class CMeldDecalPlugin
	: public Cry::IEnginePlugin
	, public ISystemEventListener
{
public:
	CRYINTERFACE_SIMPLE(Cry::IEnginePlugin)
	CRYGENERATE_SINGLETONCLASS_GUID(CMeldDecalPlugin, "Plugin_MeldDecal", "e98ac4f1-657c-45cd-bd52-0df322e61792"_cry_guid)

	virtual ~CMeldDecalPlugin();

	// Cry::IEnginePlugin
	virtual bool Initialize(SSystemGlobalEnvironment& env, const SSystemInitParams& initParams) override;
	// ~Cry::IEnginePlugin

	// ISystemEventListener
	virtual void OnSystemEvent(ESystemEvent event, UINT_PTR wparam, UINT_PTR lparam) override;
	// ~ISystemEventListener
};
