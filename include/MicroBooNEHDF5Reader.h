/**
 *  @file   LArOpenDataReco/include/MicroBooNEHDF5Reader.h
 * 
 *  @brief  Header file for MicroBooNEHDF5Reader
 * 
 *  $Log: $
 */
#ifndef MICROBOONE_HDF5_READER_H
#define MICROBOONE_HDF5_READER_H 1

#include <H5Cpp.h>
#include <map>
#include <vector>

#include "Pandora/Pandora.h"

#include "InputEvent.h"

namespace lar_open_data_reco
{

/**
 *  @brief  Class to read MicroBooNE formatted HDF5 open data
 */
class MicroBooNEHDF5Reader
{
public:
    typedef std::map<unsigned int, std::pair<unsigned int, unsigned int>> TableLookupMap;

    /**
     *  @brief  Constructor
     *
     *  @param  fileName the name of the HDF5 file to open
     *  @param  nEventsToProcess the number of events to process
     *  @param  nEventsToSkip the number of events at the start of the file to skip
     *  @param  pPandora pointer to the pandora instance
     */
    MicroBooNEHDF5Reader(const std::string fileName, const int nEventsToProcess, const unsigned int nEventsToSkip, const pandora::Pandora *pPandora);

    /**
     *  @brief  Read the requested events
     *
     *  @return the vector of events
     */
    std::vector<InputEvent> ReadAllEvents();

private:
    /**
     *  @brief  Fill the lookup maps to simplier table reading
     */
    void BuildTableLookupMaps(const unsigned int nEvents, const std::vector<int> &wireHitTableIndex,
        const std::vector<int> &opticalHitTableIndex, const std::vector<int> &edepTableIndex, const std::vector<int> &mcParticleTableIndex);

    /**
     *  @brief  Read a single event
     *
     *  @param  eventNumber the event number
     */
    InputEvent ReadEvent(const unsigned int eventNumber) const;

    /**
     *  @brief  Get the neutrino from the event table
     *
     *  @param  eventNumber the event number
     *  @param  event the event
     */
    InputMCParticle ReadNeutrino(const unsigned int eventNumber, InputEvent &event) const;

    /**
     *  @brief  Read the wire hits
     *
     *  @param  eventNumber the event number
     */
    std::vector<InputWireHit> ReadWireHits(const unsigned int eventNumber) const;

    /**
     *  @brief  Read the optical hits
     *
     *  @param  eventNumber the event number
     *  @param  nWireHits number of wire hits to offset the hit ids
     */
    std::vector<InputOpticalHit> ReadOpticalHits(const unsigned int eventNumber, const unsigned int nWireHits) const;

    /**
     *  @brief  Read the mc particles
     *
     *  @param  eventNumber the event number
     */
    std::vector<InputMCParticle> ReadMCParticles(const unsigned int eventNumber) const;

    /**
     *  @brief  Read the data from the HDF5 file
     *
     *  @param  group the H5 group object
     *  @param  datasetName the name of the dataset to read
     *  @param  dataType the type of the data to read
     *
     *  @return the vector of type T
     */
    template <typename T>
    std::vector<T> ReadDataset(const H5::Group &group, const std::string &datasetName, const H5::PredType &dataType) const;

    /**
     *  @brief  Read a block of data from the HDF5 file
     *
     *  @param  group the H5 group object
     *  @param  datasetName the name of the dataset to read
     *  @param  dataType the type of the data to read
     *  @param  startRow the row in the table to start readaing from
     *  @param  numberOfRows the number of rows to read
     *  @param  numberOfColumns the number of columns to read (typically one)
     *
     *  @return the vector of type T
     */
    template <typename T>
    std::vector<T> ReadDatasetSlab(const H5::Group &group, const std::string &datasetName, const H5::PredType &dataType,
        const hsize_t startRow, const hsize_t numberOfRows, const hsize_t numberOfColumns) const;

    H5::H5File m_h5File;                       ///< The HDF5 to read
    int m_nEventsToProcess;                    ///< Number of events to process
    unsigned int m_nEventsToSkip;              ///< Number of hits to skip at the start of the file
    TableLookupMap m_wireHitTableLookupMap;    ///< Start row and number of rows to look up in hit table
    TableLookupMap m_opticalHitTableLookupMap; ///< Start row and number of rows to look up in hit table
    TableLookupMap m_edepTableLookupMap;       ///< Start row and number of rows to look up in edep table
    TableLookupMap m_mcParticleTableLookupMap; ///< Start row and number of rows to look up in mc particle table
    const pandora::Pandora *m_pPandora;        ///< Pointer to pandora instance
};

} // namespace lar_open_data_reco

#endif // #ifndef MICROBOONE_HDF5_READER_H
