/**
 *  @file   LArOpenDataReco/src/MicroBooNEHelper.cc
 * 
 *  @brief  Implementation file for MicroBooNEHelper
 * 
 *  $Log: $
 */

// All hard coded magic numbers here come from the open data github:
// https://github.com/uboone/OpenSamples/blob/v02/microboone_utils.py

#include "Managers/PluginManager.h"
#include "Pandora/Pandora.h"
#include "Pandora/PandoraEnumeratedTypes.h"
#include "Plugins/LArTransformationPlugin.h"

#include "MicroBooNEHelper.h"

using namespace pandora;

namespace lar_open_data_reco
{

CartesianVector MicroBooNEHelper::GetYZFromWire(const unsigned int wire, const HitType view)
{
    CartesianVector startPos(GetWireStartPosition(wire, view));
    CartesianVector endPos(GetWireEndPosition(wire, view));
    return (startPos + endPos) * 0.5f;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

float MicroBooNEHelper::GetXFromTime(const unsigned int tdc)
{
    constexpr float time2cm{0.0548965f}; //accounts for sampling and drift velocity
    constexpr float trigOffset{800.f};
    return (static_cast<float>(tdc) - trigOffset) * time2cm;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

CartesianVector MicroBooNEHelper::GetOpticalHitXYZ(const Pandora *pPandora, const unsigned int uWire, const unsigned int vWire, const unsigned int wWire)
{
    constexpr float x{12.5f};
    constexpr float wireSigma{1.f};
    double y{0.f};
    double z{0.f};
    double chi2{0.f};

    // This is very convoluted but how things need to work
    const CartesianVector tempPos(GetYZFromWire(wWire, TPC_VIEW_W));
    const float uPos(pPandora->GetPlugins()->GetLArTransformationPlugin()->YZtoU(tempPos.GetY(), tempPos.GetZ()));
    const float vPos(pPandora->GetPlugins()->GetLArTransformationPlugin()->YZtoV(tempPos.GetY(), tempPos.GetZ()));
    const float wPos(pPandora->GetPlugins()->GetLArTransformationPlugin()->YZtoW(tempPos.GetY(), tempPos.GetZ()));

    pPandora->GetPlugins()->GetLArTransformationPlugin()->GetMinChiSquaredYZ(uPos, vPos, wPos, wireSigma, wireSigma, wireSigma, y, z, chi2);

    return CartesianVector(x, y, z);
}

//-----------------------------------------------------------------------------------------------------------------------------------------

void MicroBooNEHelper::ValidateWire(const unsigned int wire, const HitType view)
{
    if (view < TPC_VIEW_U || view > TPC_VIEW_W)
        throw std::out_of_range("MicroBooNEHelper: plane " + std::to_string(view) + " is out of range");

    const unsigned int maxWire = (view == TPC_VIEW_W) ? 3456 : 2400;

    if (wire >= maxWire)
        throw std::out_of_range("MicroBooNEHelper: wire " + std::to_string(wire) + " is out of range for plane " + std::to_string(view));
}

//-----------------------------------------------------------------------------------------------------------------------------------------

CartesianVector MicroBooNEHelper::GetWireStartPosition(const unsigned int wire, const HitType view)
{
    ValidateWire(wire, view);

    const float w = static_cast<float>(wire);

    switch (view)
    {
        case TPC_VIEW_U:
            return CartesianVector(0.f, std::max(117.153f - 0.34641f * w, -115.505f), std::max(-402.941f + 0.6f * w, 0.0352608f));

        case TPC_VIEW_V:
            return CartesianVector(-0.3f, std::min(-115.213f + 0.34641f * w, 117.445f), std::max(-402.941f + 0.6f * w, 0.0352608f));

        case TPC_VIEW_W:
            return CartesianVector(-0.6f, -115.53f, 0.25f + 0.3f * w);

        default:
            throw std::out_of_range("Invalid MicroBooNE plane");
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------

CartesianVector MicroBooNEHelper::GetWireEndPosition(const unsigned int wire, const HitType view)
{
    ValidateWire(wire, view);

    const float w = static_cast<float>(wire);

    switch (view)
    {
        case TPC_VIEW_U:
            return CartesianVector(0.f, std::min(715.8006f - 0.34640f * w, 117.445f), std::min(0.541f + 0.6f * w, 1036.96f));

        case TPC_VIEW_V:
            return CartesianVector(-0.3f, std::max(-713.8606f + 0.34640f * w, -115.505f), std::min(0.541f + 0.6f * w, 1036.96f));

        case TPC_VIEW_W:
            return CartesianVector(-0.6f, 117.47f, 0.25f + 0.3f * w);

        default:
            throw std::out_of_range("Invalid MicroBooNE plane");
    }
}

} // namespace lar_open_data_reco
