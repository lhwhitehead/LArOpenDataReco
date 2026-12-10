/**
 *  @file   LArOpenDataReco/include/InputMCParticle.h
 * 
 *  @brief  Header file for InputMCParticle.
 * 
 *  $Log: $
 */
#ifndef INPUT_MC_PARTICLE_H
#define INPUT_MC_PARTICLE_H 1

#include "Objects/CartesianVector.h"
#include "Pandora/Pandora.h"

#include "larpandoracontent/LArObjects/LArMCParticle.h"

namespace lar_open_data_reco
{

/**
 *  @brief Class to store mc particles read from HDF5 files
 */
class InputMCParticle
{
public:
    InputMCParticle();
    /**
     *  @brief  Constructor
     *
     *  @param  id the mc particle id
     *  @param  parentId the parent mc particle id
     *  @param  pdg the PDG code
     *  @param  vertexPos the vertex position
     *  @param  endPos the end position
     *  @param  momentum the momentum when the mc particle was produced
     */
    InputMCParticle(const unsigned int id, const unsigned int parentId, const int pdg, const pandora::CartesianVector &vertexPos,
        const pandora::CartesianVector &endPos, const float momentum);

    /**
     *  @brief  Get the mc particle id
     *
     *  @return the mc particle id
     */
    unsigned int GetId() const;

    /**
     *  @brief  Get the parent mc particle id
     *
     *  @return the parent mc particle id
     */
    unsigned int GetParentId() const;

    /**
     *  @brief  Get the pdg code
     *
     *  @return the pdg code
     */
    int GetPdgCode() const;

    /**
     *  @brief  Get the vertex position
     *
     *  @return the vertex position
     */
    pandora::CartesianVector GetVertexPosition() const;

    /**
     *  @brief  Get the end position
     *
     *  @return the end position
     */
    pandora::CartesianVector GetEndPosition() const;

    /**
     *  @brief  Get the momentum
     *
     *  @return the momentum
     */
    float GetMomentum() const;

    /**
     *  @brief  Get the energy
     *
     *  @return the energy
     */
    float GetEnergy() const;

    /**
     *  @brief  Get the mc particle in a format to create a pandora::MCParticle
     *
     *  @return the mc particle particle parameters
     */
    lar_content::LArMCParticleParameters ConvertToPandoraLArMCParticleParameters(const pandora::Pandora *pPandora) const;

private:
    unsigned int m_id;                      ///< G4 id
    unsigned int m_parentId;                ///< Parent particle G4 id
    int m_pdg;                              ///< PDG code
    pandora::CartesianVector m_vertexPos;   ///< Vertex position vector
    pandora::CartesianVector m_endPos;      ///< End position vector
    float m_momentum;                       ///< Particle momentum
    float m_energy;                         ///< Particle energy
};

//-----------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------

inline unsigned int InputMCParticle::GetId() const
{
    return m_id;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline unsigned int InputMCParticle::GetParentId() const
{
    return m_parentId;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline int InputMCParticle::GetPdgCode() const
{
    return m_pdg;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline pandora::CartesianVector InputMCParticle::GetVertexPosition() const
{
    return m_vertexPos;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline pandora::CartesianVector InputMCParticle::GetEndPosition() const
{
    return m_endPos;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline float InputMCParticle::GetMomentum() const
{
    return m_momentum;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline float InputMCParticle::GetEnergy() const
{
    return m_energy;
}

} // namespace lar_open_data_reco

#endif // #ifndef INPUT_MC_PARTICLE_H
