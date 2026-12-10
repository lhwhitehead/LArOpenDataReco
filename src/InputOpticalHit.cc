/**
 *  @file   LArOpenDataReco/src/InputOpticalHit.cc
 * 
 *  @brief  Implementation file for InputOpticalHit.
 * 
 *  $Log: $
 */

#include "Managers/PluginManager.h"
#include "Pandora/Pandora.h"
#include "Plugins/LArTransformationPlugin.h"

#include "InputOpticalHit.h"
#include "MicroBooNEHelper.h"

namespace lar_open_data_reco
{

InputOpticalHit::InputOpticalHit(
    const unsigned int id, const pandora::CartesianVector &pos, const unsigned int peakTime, const unsigned int width, const float charge) :
    m_id(id),
    m_pos(pos),
    m_peakTime(peakTime),
    m_width(width),
    m_charge(charge)
{
}

//-----------------------------------------------------------------------------------------------------------------------------------------

lar_content::LArHitParameters InputOpticalHit::ConvertToPandoraLArHitParameters() const
{
    // Some magic numbers here from
    // https://github.com/LArSoft/larpandora/blob/develop/larpandora/LArPandoraInterface/LArPandoraInput.cxx
    lar_content::LArHitParameters hitParameters;

    hitParameters.m_hitType = pandora::OPTICAL;
    hitParameters.m_positionVector = m_pos;
    hitParameters.m_expectedDirection = pandora::CartesianVector(0.f, 0.f, 1.f);
    hitParameters.m_cellNormalVector = pandora::CartesianVector(0.f, 0.f, 1.f);
    hitParameters.m_cellSize0 = 20.; // PMT size?
    hitParameters.m_cellSize1 = 20.;
    hitParameters.m_cellThickness = 20.;
    hitParameters.m_cellGeometry = pandora::RECTANGULAR;
    hitParameters.m_time = m_peakTime;
    hitParameters.m_startTime = m_peakTime;
    hitParameters.m_width = m_width;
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
    hitParameters.m_channelId = m_id;

    return hitParameters;
}

} // namespace lar_open_data_reco
