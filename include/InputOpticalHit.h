/**
 *  @file   LArOpenDataReco/include/InputOpticalHit.h
 * 
 *  @brief  Header file for InputOpticalHit.
 * 
 *  $Log: $
 */
#ifndef INPUT_OPTICAL_HIT_H
#define INPUT_OPTICAL_HIT_H 1

#include "larpandoracontent/LArObjects/LArCaloHit.h"

namespace lar_open_data_reco
{

/**
 *  @brief  Class to store the optical hits read from the HDF5 files
 */
class InputOpticalHit
{
public:
    /**
     *  @brief Constructor
     *
     *  @param id the hit id
     *  @param pos the 3d position of the optical detector
     *  @param peakTime the peak time in ticks
     *  @param width the width of the pulse in time ticks
     *  @param charge the raw charge of the hit
     */
    InputOpticalHit(const unsigned int id, const pandora::CartesianVector &pos, const unsigned int peakTime, const unsigned int width, const float charge);

    /**
     *  @brief  Get the representation of the hit needed to create a Pandora CaloHit
     *
     *  @return the hit parameters
     */
    lar_content::LArHitParameters ConvertToPandoraLArHitParameters() const;

    /**
     *  @brief  Get the hit id
     *
     *  @return the hit id
     */
    unsigned int GetId() const;

    /**
     *  @brief  Get the position
     *
     *  @return the position
     */
    pandora::CartesianVector GetPosition() const;

    /**
     *  @brief  Get the peak time in ticks
     *
     *  @return the peak time in ticks
     */
    unsigned int GetPeakTime() const;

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

private:
    unsigned int m_id;              ///< Hit id
    pandora::CartesianVector m_pos; ///< The position
    unsigned int m_peakTime;        ///< The time tick
    unsigned int m_width;           ///< The width in time
    float m_charge;                 ///< The charge
};

//-----------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------

inline unsigned int InputOpticalHit::GetId() const
{
    return m_id;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline pandora::CartesianVector InputOpticalHit::GetPosition() const
{
    return m_pos;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline unsigned int InputOpticalHit::GetPeakTime() const
{
    return m_peakTime;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline unsigned int InputOpticalHit::GetWidth() const
{
    return m_width;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline float InputOpticalHit::GetCharge() const
{
    return m_charge;
}

} // namespace lar_open_data_reco

#endif // #ifndef INPUT_OPTICAL_HIT_H
