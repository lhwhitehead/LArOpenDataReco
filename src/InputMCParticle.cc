/**
 *  @file   LArOpenDataReco/src/InputMCParticle.cc
 * 
 *  @brief  Implementation file for InputMCParticle.
 * 
 *  $Log: $
 */

#include "Pandora/PdgTable.h"

#include "InputMCParticle.h"

using namespace pandora;
using namespace lar_content;

namespace lar_open_data_reco
{

InputMCParticle::InputMCParticle() :
    m_id(0),
    m_parentId(0),
    m_pdg(0),
    m_vertexPos(CartesianVector(0.f, 0.f, 0.f)),
    m_endPos(CartesianVector(0.f, 0.f, 0.f)),
    m_momentum(0.f),
    m_energy(0.f)
{
}

//-----------------------------------------------------------------------------------------------------------------------------------------

InputMCParticle::InputMCParticle(const unsigned int id, const unsigned int parentId, const int pdg, const CartesianVector &vertexPos,
    const CartesianVector &endPos, const float momentum) :
    m_id(id),
    m_parentId(parentId),
    m_pdg(pdg),
    m_vertexPos(vertexPos),
    m_endPos(endPos),
    m_momentum(momentum)
{
    float mass{0.f};
    m_energy = 0.f;
    try
    {
        mass = PdgTable::GetParticleMass(m_pdg);
        m_energy = std::sqrt(mass * mass + m_momentum * m_momentum);
    }
    catch (StatusCodeException)
    {
        std::cerr << "InputMCParticle: particle of type " << pdg << " not found in pandora::PdgTable. Setting mass and energy to zero" << std::endl;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------

LArMCParticleParameters InputMCParticle::ConvertToPandoraLArMCParticleParameters(const Pandora *pPandora) const
{
    LArMCParticleParameters mcParams;

    mcParams.m_energy = m_energy;
    mcParams.m_visibleEnergy = m_energy;
    mcParams.m_vertex = m_vertexPos;
    mcParams.m_endpoint = m_endPos;
    mcParams.m_momentum = (m_endPos - m_vertexPos) * m_momentum;
    mcParams.m_endDirection = CartesianVector(0.f, 0.f, 0.f);
    mcParams.m_particleId = m_pdg;
    mcParams.m_mcParticleType = MC_3D;
    mcParams.m_pParentAddress = (void *)((intptr_t)m_id);
    mcParams.m_nuanceCode = 2000;
    mcParams.m_process = lar_content::MC_PROC_UNKNOWN;
    mcParams.m_nTrajPoints = 0;
    mcParams.m_trajPoints = {};
    mcParams.m_isCC = false;
    return mcParams;
}

} // namespace lar_open_data_reco
