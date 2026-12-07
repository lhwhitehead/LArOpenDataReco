/**
 *  @file   LArOpenDataReco/include/InputHit2D.h
 * 
 *  @brief  Header file for InputHit2D.
 * 
 *  $Log: $
 */
#ifndef INPUT_HIT_2D_H
#define INPUT_HIT_2D_H 1

#include "larpandoracontent/LArObjects/LArCaloHit.h"

namespace pandora
{
class Pandora;
}

namespace lar_open_data_reco
{

/**
 *  @brief  Class to store the 2D hits read from the HDF5 files
 */
class InputHit2D
{
public:
    /**
     *  @brief Constructor
     *
     *  @param id the hit id
     *  @param view the readout plane
     *  @param wire the wire number
     *  @param tdc the time tick
     *  @param width the width of the pulse in time
     *  @param charge the raw charge of the hit
     */
    InputHit2D(const unsigned int id, const pandora::HitType view, const unsigned int wire, const unsigned int tdc,
        const unsigned int width, const float charge);

    /**
     *  @brief  Get the representation of the hit needed to create a Pandora CaloHit
     *
     *  @return the hit parameters
     */
    lar_content::LArHitParameters ConvertToPandoraLArCaloHitParameters(const pandora::Pandora *pPandora) const;

    /**
     *  @brief  Get the hit id
     *
     *  @return the hit id
     */
    unsigned int GetId() const;

    /**
     *  @brief  Get the readout plane view
     *
     *  @return the view
     */
    pandora::HitType GetView() const;

    /**
     *  @brief  Get the wire number
     *
     *  @return the wire number
     */
    unsigned int GetWire() const;

    /**
     *  @brief  Get the time tick
     *
     *  @return the time tick
     */
    unsigned int GetTdc() const;

    /**
     *  @brief  Get the hit width
     *
     *  @return the hit width
     */
    unsigned int GetWidth() const;

    /**
     *  @brief  Get the hit charge
     *
     *  @return the hit charge
     */
    float GetCharge() const;

    /**
     *  @brief  Add an MC contribution fraction
     *
     *  @param  g4Id the Geant4 Id of the MC particle
     *  @param  frac the fraction of charge from the MC particle
     */
    void AddMCParticleContribution(const unsigned int g4Id, const float frac);

    /**
     *  @brief  Get the MC contribution map
     *
     *  @return the MC contribution map
     */
    std::map<unsigned int, float> GetMCParticleContributionMap() const;

private:
    unsigned int m_id;                                 ///< Hit id
    pandora::HitType m_view;                           ///< The readout plane
    unsigned int m_wire;                               ///< The wire number
    unsigned int m_tdc;                                ///< The time tick
    unsigned int m_width;                              ///< The width in time
    float m_charge;                                    ///< The charge
    std::map<unsigned int, float> m_mcContributionMap; ///< Fraction of hit charge coming from different MC particles
};

//-----------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------

inline unsigned int InputHit2D::GetId() const
{
    return m_id;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline pandora::HitType InputHit2D::GetView() const
{
    return m_view;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline unsigned int InputHit2D::GetWire() const
{
    return m_wire;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline unsigned int InputHit2D::GetTdc() const
{
    return m_tdc;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline unsigned int InputHit2D::GetWidth() const
{
    return m_width;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline float InputHit2D::GetCharge() const
{
    return m_charge;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline void InputHit2D::AddMCParticleContribution(const unsigned int g4Id, const float frac)
{
    m_mcContributionMap[g4Id] = frac;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline std::map<unsigned int, float> InputHit2D::GetMCParticleContributionMap() const
{
    return m_mcContributionMap;
}

} // namespace lar_open_data_reco

#endif // #ifndef INPUT_HIT_2D_H
