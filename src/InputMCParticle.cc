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
        std::cout << "Particle not found in the PDG table... setting mass and energy to zero" << std::endl;
    }
}

LArMCParticleParameters InputMCParticle::ConvertToPandoraLArMCParticleParameters() const
{
    LArMCParticleParameters mcParams;

    return mcParams;
}

} // namespace lar_open_data_reco
