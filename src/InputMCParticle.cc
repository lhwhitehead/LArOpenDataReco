#include "InputMCParticle.h"

using namespace pandora;
using namespace lar_content;

namespace lar_open_data_reco {

  InputMCParticle::InputMCParticle(const unsigned int id,
                                   const unsigned int parentId,
                                   const int pdg,
                                   const CartesianVector& vertexPos,
                                   const CartesianVector& endPos,
                                   const float momentum)
    : m_id(id)
    , m_parentId(parentId)
    , m_pdg(pdg)
    , m_vertexPos(vertexPos)
    , m_endPos(endPos)
    , m_vertexP(momentum)
  {}

  LArMCParticleParameters InputMCParticle::ConvertToPandoraLArMCParticleParameters() const
  {
    LArMCParticleParameters mcParams;

    return mcParams;
  }

} // namespace lar_open_data_reco
