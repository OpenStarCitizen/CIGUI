#include "StdAfx.h"
#include "Defs/BindingsOperationsParameters_def.inl"
#include "BuildingBlocks/BuildingBlocks_CanvasSceneNode.h"

void SBuildingBlocks_BindingsBooleanComponentParameterDef::InitializeParamField(CBuildingBlocks_CanvasSceneNode& rCanvasNode) const
{
	rCanvasNode.InitializeBooleanParamField(m_parameter, m_defaultValue);
}

void SBuildingBlocks_BindingsIntegerComponentParameterDef::InitializeParamField(CBuildingBlocks_CanvasSceneNode& rCanvasNode) const
{
	rCanvasNode.InitializeIntegerParamField(m_parameter, m_defaultValue);
}

void SBuildingBlocks_BindingsNumberComponentParameterDef::InitializeParamField(CBuildingBlocks_CanvasSceneNode& rCanvasNode) const
{
	rCanvasNode.InitializeNumberParamField(m_parameter, m_defaultValue);
}

void SBuildingBlocks_BindingsStringComponentParameterDef::InitializeParamField(CBuildingBlocks_CanvasSceneNode& rCanvasNode) const
{
	rCanvasNode.InitializeStringParamField(m_parameter, CryStringT<char>(m_defaultValue.c_str()));
}

void SBuildingBlocks_BindingsLocalizationComponentParameterDef::InitializeParamField(CBuildingBlocks_CanvasSceneNode& rCanvasNode) const
{
	rCanvasNode.InitializeLocalizationParamField(m_parameter, CLocString(m_defaultValue));
}

void SBuildingBlocks_BindingsColorComponentParameterDef::InitializeParamField(CBuildingBlocks_CanvasSceneNode& rCanvasNode) const
{
	rCanvasNode.InitializeColorParamField(m_parameter, m_defaultValue.GetGammaB());
}
