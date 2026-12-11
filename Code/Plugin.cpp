// Follows the C++ plugin template of CRYENGINE 5.7.1 (Templates/cpp/Plugin).
#include "StdAfx.h"
#include "Plugin.h"

#include <CryCore/StaticInstanceList.h>
#include <CrySchematyc/Env/IEnvRegistry.h>
#include <CrySchematyc/Env/EnvPackage.h>

// Included only once per DLL module.
#include <CryCore/Platform/platform_impl.inl>

CMeldDecalPlugin::~CMeldDecalPlugin()
{
	if (gEnv->pSchematyc)
	{
		gEnv->pSchematyc->GetEnvRegistry().DeregisterPackage(CMeldDecalPlugin::GetCID());
	}

	if (ISystem* pSystem = GetISystem())
	{
		pSystem->GetISystemEventDispatcher()->RemoveListener(this);
	}
}

bool CMeldDecalPlugin::Initialize(SSystemGlobalEnvironment& env, const SSystemInitParams& initParams)
{
	env.pSystem->GetISystemEventDispatcher()->RegisterListener(this, "CMeldDecalPlugin");

	return true;
}

void CMeldDecalPlugin::OnSystemEvent(ESystemEvent event, UINT_PTR wparam, UINT_PTR lparam)
{
	switch (event)
	{
	case ESYSTEM_EVENT_REGISTER_SCHEMATYC_ENV:
		{
			if (gEnv->pSchematyc)
			{
				// Registers what the sources of this plugin listed with CRY_STATIC_AUTO_REGISTER_FUNCTION: the component
				gEnv->pSchematyc->GetEnvRegistry().RegisterPackage(
					stl::make_unique<Schematyc::CEnvPackage>(
						CMeldDecalPlugin::GetCID(),
						"MeldDecal",
						"Meld Decal",
						"Meld Decal component",
						[](Schematyc::IEnvRegistrar& registrar)
						{
							Detail::CStaticAutoRegistrar<Schematyc::IEnvRegistrar&>::InvokeStaticCallbacks(registrar);
						}
						)
					);
			}
		}
		break;
	}
}

CRYREGISTER_SINGLETON_CLASS(CMeldDecalPlugin)
