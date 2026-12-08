#include "StdAfx.h"
#include "Defs/BuildingBlocksModularKit_def.inl"
#include "BuildingBlocks/BuildingBlocks_Types.h"
#include "Defs/BuildingBlocksModularKit_edef.inl"
#include <CryCore/Assert/CigAssert.h>
#include <CryDataCore/IDataCore.h>
#include <CrySystem/ISystem.h>

class BuildingBlocks_ModularKit_def_AutoRegister : public IDataCoreStructureAutoRegister
{
public:
	virtual void Register() override
	{
		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage("IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:982;Datacore Enums must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		ISystem* const pSystem = gEnv ? gEnv->pSystem : nullptr;
		if (!pSystem || !pSystem->GetIDataCore())
		{
			cigHandleCodeAssertStaticMessage("GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:983;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		IDataCore* const pDC = pSystem->GetIDataCore();
		pDC->RegisterEnumerable("BB_FillStyle", sizeof(EBuildingBlocks_FillStyle::Enum), EBuildingBlocks_FillStyle::DataCoreGetEnums(), "EBuildingBlocks_FillStyle");
		pDC->RegisterEnumerable("BB_AxisDirection", sizeof(EBuildingBlocks_AxisDirection::Enum), EBuildingBlocks_AxisDirection::DataCoreGetEnums(), "EBuildingBlocks_AxisDirection");
		pDC->RegisterEnumerable("BB_DropdownAlignment", sizeof(EBuildingBlocks_DropdownAlignment::Enum), EBuildingBlocks_DropdownAlignment::DataCoreGetEnums(), "EBuildingBlocks_DropdownAlignment");
		pDC->RegisterEnumerable("BB_SeparatorStyle", sizeof(EBuildingBlocks_SeparatorStyle::Enum), EBuildingBlocks_SeparatorStyle::DataCoreGetEnums(), "EBuildingBlocks_SeparatorStyle");
		pDC->RegisterEnumerable("BB_ProgressMeterState", sizeof(EBuildingBlocks_ProgressMeterState::Enum), EBuildingBlocks_ProgressMeterState::DataCoreGetEnums(), "EBuildingBlocks_ProgressMeterState");
		pDC->RegisterEnumerable("BB_ContentBoxPosition", sizeof(EBuildingBlocks_ContentBoxPosition::Enum), EBuildingBlocks_ContentBoxPosition::DataCoreGetEnums(), "EBuildingBlocks_ContentBoxPosition");

		RegisterDataCoreEnum<EBuildingBlocks_TextFieldWidgetStylePreset::Enum>();

		pDC->RegisterEnumerable("BB_IconWidgetPreset", sizeof(EBuildingBlocks_IconWidgetPreset::Enum), EBuildingBlocks_IconWidgetPreset::DataCoreGetEnums(), "EBuildingBlocks_IconWidgetPreset");
		pDC->RegisterEnumerable("BB_BackgroundType", sizeof(EBuildingBlocks_BackgroundType::Enum), EBuildingBlocks_BackgroundType::DataCoreGetEnums(), "EBuildingBlocks_BackgroundType");
		pDC->RegisterEnumerable("BB_TextureOrientation", sizeof(EBuildingBlocks_TextureOrientation::Enum), EBuildingBlocks_TextureOrientation::DataCoreGetEnums(), "EBuildingBlocks_TextureOrientation");
		pDC->RegisterEnumerable("BB_FlipDirection", sizeof(EBuildingBlocks_FlipDirection::Enum), EBuildingBlocks_FlipDirection::DataCoreGetEnums(), "EBuildingBlocks_FlipDirection");

		if (!IDataCoreStructureAutoRegister::IsRegistering())
		{
			cigHandleCodeAssertStaticMessage("IDataCoreStructureAutoRegister::IsRegistering();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:974;Datacore Structs must be registered using DC_DECLARE_AUTO_REGISTER macro block!");
		}

		if (!pSystem || !pSystem->GetIDataCore())
		{
			cigHandleCodeAssertStaticMessage("GetISystem() && GetISystem()->GetIDataCore();C:\\workspace\\CryEngine\\Code\\CryEngine\\CryCommon\\IDataCore.h:975;Modules loaded before Datacore (including CryCommon) cannot use DC_DECLARE_AUTO_REGISTER. Please register struct in appropriate module");
		}

		SBuildingBlocks_ComponentLabelPropertiesDef::Register("BuildingBlocks_ComponentLabelProperties", pDC, false);
		SBuildingBlocks_ComponentCaptionPropertiesDef::Register("BuildingBlocks_ComponentCaptionProperties", pDC, false);
		SBuildingBlocks_ComponentIconPropertiesDef::Register("BuildingBlocks_ComponentIconProperties", pDC, false);
		SBuildingBlocks_ComponentBadgePropertiesDef::Register("BuildingBlocks_ComponentBadgeProperties", pDC, false);
		SBuildingBlocks_ComponentTexturePropertiesDef::Register("BuildingBlocks_ComponentTextureProperties", pDC, false);
	}
};

static BuildingBlocks_ModularKit_def_AutoRegister s__BuildingBlocks_ModularKit_def_AutoRegister;
