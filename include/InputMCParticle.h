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

    unsigned int GetId() const;
    unsigned int GetParentId() const;

    int GetPdgCode() const;
    pandora::CartesianVector GetVertexPosition() const;
    pandora::CartesianVector GetVertexDirection() const;
    pandora::CartesianVector GetEndPosition() const;
    pandora::CartesianVector GetEndDirection() const;
    float GetVertexMomentum() const;
    float GetEndMomentum() const;

    lar_content::LArMCParticleParameters ConvertToPandoraLArMCParticleParameters() const; 

private:
    unsigned int m_id;
    unsigned int m_parentId;
    int m_pdg;
    pandora::CartesianVector m_vertexPos;
    pandora::CartesianVector m_vertexDir;
    pandora::CartesianVector m_endPos;
    pandora::CartesianVector m_endDir;
    float m_vertexP;
    float m_endP;
};

inline unsigned int InputMCParticle::GetId() const
{
    return m_id;
}

inline unsigned int InputMCParticle::GetParentId() const
{
    return m_parentId;
}

inline int InputMCParticle::GetPdgCode() const
{
    return m_pdg;
}

inline pandora::CartesianVector InputMCParticle::GetVertexPosition() const
{
    return m_vertexPos;
}

inline pandora::CartesianVector InputMCParticle::GetVertexDirection() const
{
    return m_vertexDir;
}

inline pandora::CartesianVector InputMCParticle::GetEndPosition() const
{
    return m_endPos;
}

inline pandora::CartesianVector InputMCParticle::GetEndDirection() const
{
    return m_endDir;
}

inline float InputMCParticle::GetVertexMomentum() const
{
    return m_vertexP;
}

inline float InputMCParticle::GetEndMomentum() const
{
    return m_endP;
}

} // namespace lar_open_data_reco

#endif // #ifndef INPUT_MC_PARTICLE_H

