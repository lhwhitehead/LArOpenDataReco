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
#include <vector>

#include "InputEvent.h"

namespace lar_open_data_reco
{

class MicroBooNEHDF5Reader
{
public:
    MicroBooNEHDF5Reader(const std::string fileName, const int nEventsToProcess, const unsigned int nEventsToSkip);

    std::vector<InputEvent> ReadAllEvents();

private:
    InputEvent ReadEvent(const unsigned int hitOffset, const unsigned int nHits);

    template <typename T> std::vector<T> ReadDataset(
    const H5::Group &group,
    const std::string &datasetName,
    const H5::PredType &dataType);

    template <typename T> std::vector<T> ReadDatasetSlab(
    const H5::Group &group,
    const std::string &datasetName,
    const H5::PredType &dataType,
    const hsize_t startRow,
    const hsize_t numberOfRows,
    const hsize_t numberOfColumns);

    H5::H5File m_h5File;
    unsigned int m_nEventsToProcess;
    unsigned int m_nEventsToSkip;
};

} // namespace lar_open_data_reco

#endif // #ifndef MICROBOONE_HDF5_READER_H
