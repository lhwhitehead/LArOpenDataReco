/**
 *  @file   LArOpenDataReco/include/MicroBooNEHelper.h
 * 
 *  @brief  Header file for MicroBooNEHelper
 * 
 *  $Log: $
 */

#ifndef MICROBOONE_HELPER_H
#define MICROBOONE_HELPER_H

#include "Objects/CartesianVector.h"
#include "Pandora/Pandora.h"
#include "Pandora/PandoraEnumeratedTypes.h"

namespace lar_open_data_reco
{

/**
 *  @brief Class to provide MicroBooNE specific functionality
 */
class MicroBooNEHelper
{
public:
    /**
     *  @brief  Get the YZ position of the centre of a wire in view
     *
     *  @param  wire the wire number
     *  @param  view the readout view
     *
     *  @return the corresponding YZ position
     */
    static pandora::CartesianVector GetYZFromWire(const unsigned int wire, const pandora::HitType view);

    /**
     *  @brief  Convert time ticks to x position
     *
     *  @return the x coordinate
     */
    static float GetXFromTime(const unsigned int tdc);

    /**
     *  @brief  Get the (x, y, z) position of an optical hit
     *
     *  @param pPandora a pointer to the pandora instance
     *  @param uWire the position of the photon detector in the u view
     *  @param vWire the position of the photon detector in the v view
     *  @param wWire the position of the photon detector in the w view
     *
     *  @return the (x, y, z) position of the optical hit
     */
    static pandora::CartesianVector GetOpticalHitXYZ(
        const pandora::Pandora *pPandora, const unsigned int uWire, const unsigned int vWire, const unsigned int wWire);

private:
    /**
     *  @brief Get the start position of a wire
     *
     *  @param wire the wire number
     *  @param view the readout plane (0, 1 or 2)
     *
     *  @return the wire start position
     */
    static pandora::CartesianVector GetWireStartPosition(const unsigned int wire, const pandora::HitType view);

    /**
     *  @brief Get the end position of a wire
     *
     *  @param wire the wire number
     *  @param view the readout plane (0, 1 or 2)
     *
     *  @return the wire end position
     */
    static pandora::CartesianVector GetWireEndPosition(const unsigned int wire, const pandora::HitType view);

    /**
     *  @brief Make sure the wire is in the expected range
     *
     *  @param wire the wire number
     *  @param view the readout view
     */
    static void ValidateWire(const unsigned int wire, const pandora::HitType view);
};

} // namespace lar_open_data_reco

#endif // MICROBOONE_HELPER_H
