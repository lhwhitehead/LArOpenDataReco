/**
 *  @file   LArOpenDataReco/src/InputHit2D.cc
 * 
 *  @brief  Implementation file for InputHit2D.
 * 
 *  $Log: $
 */

#include "Managers/PluginManager.h"
#include "Pandora/Pandora.h"
#include "Plugins/LArTransformationPlugin.h"

#include "InputHit2D.h"
#include "MicroBooNEHelper.h"

namespace lar_open_data_reco
{

InputHit2D::InputHit2D(const unsigned int id, const pandora::HitType view, const unsigned int wire, const unsigned int tdc,
    const unsigned int width, const float charge) :
    m_id(id),
    m_view(view),
    m_wire(wire),
    m_tdc(tdc),
    m_width(width),
    m_charge(charge)
{
}

//-----------------------------------------------------------------------------------------------------------------------------------------

lar_content::LArHitParameters InputHit2D::ConvertToPandoraLArCaloHitParameters(const pandora::Pandora *pPandora) const
{
    // Some magic numbers here from
    // https://github.com/LArSoft/larpandora/blob/develop/larpandora/LArPandoraInterface/LArPandoraInput.cxx
    lar_content::LArHitParameters hitParameters;

    //    hitParameters.m_hitType = static_cast<pandora::HitType>(m_view + 4);
    hitParameters.m_expectedDirection = pandora::CartesianVector(0., 0., 1.);
    hitParameters.m_cellNormalVector = pandora::CartesianVector(0., 0., 1.);
    hitParameters.m_cellSize0 = 0.3; // 3mm wire spacing
    hitParameters.m_cellSize1 = m_width;
    hitParameters.m_cellThickness = 0.3;
    hitParameters.m_cellGeometry = pandora::RECTANGULAR;
    hitParameters.m_time = 0.;
    hitParameters.m_nCellRadiationLengths = 0.3 / 14.;
    hitParameters.m_nCellInteractionLengths = 0.3 / 84.;
    hitParameters.m_isDigital = false;
    hitParameters.m_hitRegion = pandora::SINGLE_REGION;
    hitParameters.m_layer = 0;
    hitParameters.m_isInOuterSamplingLayer = false;
    hitParameters.m_inputEnergy = m_charge;
    hitParameters.m_mipEquivalentEnergy = m_charge; // TODO: Update this and the next two
    hitParameters.m_electromagneticEnergy = m_charge;
    hitParameters.m_hadronicEnergy = m_charge;
    hitParameters.m_pParentAddress = (void *)((intptr_t)(m_id));
    hitParameters.m_larTPCVolumeId = 0;   // Fine for MicroBooNE
    hitParameters.m_daughterVolumeId = 0; // Fine for MicroBooNE
    hitParameters.m_channelId = m_wire;

    const float x{MicroBooNEHelper::GetXFromTime(m_tdc)};
    //    if (m_id < 10) std::cout << m_tdc << ", " << x << std::endl;

    // For position we convert wire to (y, z) and then project back
    const pandora::CartesianVector pos(MicroBooNEHelper::GetYZFromWire(m_wire, m_view));
    //    std::cout << "Hit in view " << m_view << " with wire = " << m_wire << " has YZ = " << pos << std::endl;

    //    std::cout << "Getting view dependent 2D position... ";
    hitParameters.m_hitType = m_view;
    if (m_view == pandora::TPC_VIEW_W)
    {
        const double wpos_cm(pPandora->GetPlugins()->GetLArTransformationPlugin()->YZtoW(pos.GetY(), pos.GetZ()));
        hitParameters.m_positionVector = pandora::CartesianVector(x, 0., wpos_cm);
    }
    else if (m_view == pandora::TPC_VIEW_U)
    {
        const double upos_cm(pPandora->GetPlugins()->GetLArTransformationPlugin()->YZtoU(pos.GetY(), pos.GetZ()));
        hitParameters.m_positionVector = pandora::CartesianVector(x, 0., upos_cm);
    }
    else if (m_view == pandora::TPC_VIEW_V)
    {
        const double vpos_cm(pPandora->GetPlugins()->GetLArTransformationPlugin()->YZtoV(pos.GetY(), pos.GetZ()));
        hitParameters.m_positionVector = pandora::CartesianVector(x, 0., vpos_cm);
    }
    //    std::cout << " done" << std::endl;
    //    std::cerr << "Got hit parameters for hit " << m_id << std::endl;
    return hitParameters;
}

} // namespace lar_open_data_reco
