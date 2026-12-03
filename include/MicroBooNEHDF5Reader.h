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

namespace lar_open_data_reco {

  /**
 *  @brief  Class to read MicroBooNE formatted HDF5 open data
 */
  class MicroBooNEHDF5Reader {
  public:
    /**
     *  @brief  Constructor
     *
     *  @param  fileName the name of the HDF5 file to open
     *  @param  nEventsToProcess the number of events to process
     *  @param  nEventsToSkip the number of events at the start of the file to skip
     */
    MicroBooNEHDF5Reader(const std::string fileName,
                         const int nEventsToProcess,
                         const unsigned int nEventsToSkip);

    /**
     *  @brief  Read the requested events
     *
     *  @return the vector of events
     */
    std::vector<InputEvent> ReadAllEvents();

  private:
    /**
     *  @brief  Read a single event
     *
     *  @param  hitOffset the number of hits in the hit table to skip to reach the event
     *  @param  nHits the number of hits to read for the event
     */
    InputEvent ReadEvent(const unsigned int hitOffset, const unsigned int nHits);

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
    std::vector<T> ReadDataset(const H5::Group& group,
                               const std::string& datasetName,
                               const H5::PredType& dataType);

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
    std::vector<T> ReadDatasetSlab(const H5::Group& group,
                                   const std::string& datasetName,
                                   const H5::PredType& dataType,
                                   const hsize_t startRow,
                                   const hsize_t numberOfRows,
                                   const hsize_t numberOfColumns);

    H5::H5File m_h5File;             ///< The HDF5 to read
    unsigned int m_nEventsToProcess; ///< Number of events to process
    unsigned int m_nEventsToSkip;    ///< Number of hits to skip at the start of the file
  };

} // namespace lar_open_data_reco

#endif // #ifndef MICROBOONE_HDF5_READER_H
