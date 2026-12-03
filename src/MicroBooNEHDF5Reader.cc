#include <iostream>
#include <string>
#include <vector>

#include "Pandora/PandoraEnumeratedTypes.h"

#include "MicroBooNEHDF5Reader.h"

namespace lar_open_data_reco {

  MicroBooNEHDF5Reader::MicroBooNEHDF5Reader(const std::string fileName,
                                             const int nEventsToProcess,
                                             const unsigned int nEventsToSkip)
    : m_h5File(fileName, H5F_ACC_RDONLY)
    , m_nEventsToProcess(nEventsToProcess)
    , m_nEventsToSkip(nEventsToSkip)
  {}

  std::vector<InputEvent> MicroBooNEHDF5Reader::ReadAllEvents()
  {
    H5::Group eventGroup = m_h5File.openGroup("event_table");

    const std::vector<int> eventIds(
      this->ReadDataset<int>(eventGroup, "event_id", H5::PredType::NATIVE_INT));
    const unsigned int nEvents(eventIds.size() / 3);

    std::cout << "Found " << nEvents << " events"
              << std::endl; // Dimension 3, so number of events is 1/3 of this
    std::cout << "First entry: run = " << eventIds[0] << ", subrun = " << eventIds[1]
              << ", event = " << eventIds[2] << std::endl;

    H5::Group hitGroup = m_h5File.openGroup("hit_table");
    // This gives us the number of hits per event:
    // - Even indices give the event number, and odd, the number of hits
    const std::vector<int> hitSeqCnt(
      this->ReadDataset<int>(hitGroup, "event_id.seq_cnt", H5::PredType::NATIVE_INT));
    std::vector<InputEvent> allEvents;

    unsigned int hitOffset{0};

    if (m_nEventsToProcess < 0) {
      m_nEventsToProcess = nEvents;
      m_nEventsToSkip = 0;
    }
    else if ((m_nEventsToSkip + m_nEventsToProcess) > nEvents) {
      std::cout << "Offset plus requested number of events is larger than number of events... "
                   "returning no events"
                << std::endl;
      return std::vector<InputEvent>();
    }

    std::cout << m_nEventsToSkip << ", " << m_nEventsToSkip << std::endl;
    for (unsigned int e = 0; e < m_nEventsToSkip + m_nEventsToProcess; ++e) {
      const unsigned int eventIndex = hitSeqCnt[2 * e];
      const unsigned int nHits = hitSeqCnt[1 + (2 * e)];
      if (e >= m_nEventsToSkip) {
        InputEvent event = this->ReadEvent(hitOffset, nHits);
        allEvents.emplace_back(event);
      }
      hitOffset += nHits;
    }
    std::cout << "Read " << allEvents.size() << " events" << std::endl;
    return allEvents;
  }

  InputEvent MicroBooNEHDF5Reader::ReadEvent(const unsigned int hitOffset, const unsigned int nHits)
  {

    H5::Group hitGroup = m_h5File.openGroup("hit_table");

    const std::vector<int> views(this->ReadDatasetSlab<int>(
      hitGroup, "local_plane", H5::PredType::NATIVE_INT, hitOffset, nHits, 1));
    const std::vector<int> wires(this->ReadDatasetSlab<int>(
      hitGroup, "local_wire", H5::PredType::NATIVE_INT, hitOffset, nHits, 1));
    const std::vector<int> times(this->ReadDatasetSlab<int>(
      hitGroup, "local_time", H5::PredType::NATIVE_INT, hitOffset, nHits, 1));
    const std::vector<int> widths(
      this->ReadDatasetSlab<int>(hitGroup, "rms", H5::PredType::NATIVE_INT, hitOffset, nHits, 1));
    const std::vector<float> charges(this->ReadDatasetSlab<float>(
      hitGroup, "integral", H5::PredType::NATIVE_FLOAT, hitOffset, nHits, 1));

    InputEvent event;
    for (unsigned int h = 0; h < wires.size(); ++h) {
      event.AddHit(InputHit2D(h, static_cast<pandora::HitType>(views[h] + 4), wires[h], times[h], widths[h], charges[h]));
    }
    return event;
  }

  template <typename T>
  std::vector<T> MicroBooNEHDF5Reader::ReadDataset(const H5::Group& group,
                                                   const std::string& datasetName,
                                                   const H5::PredType& dataType)
  {
    H5::DataSet dataset = group.openDataSet(datasetName);
    H5::DataSpace dataspace = dataset.getSpace();
    const int rank = dataspace.getSimpleExtentNdims();
    std::vector<hsize_t> dimensions(rank);

    dataspace.getSimpleExtentDims(dimensions.data());
    hsize_t totalSize = 1;

    for (const hsize_t dimension : dimensions)
      totalSize *= dimension;

    std::vector<T> data(totalSize);
    dataset.read(data.data(), dataType);

    return data;
  }

  template <typename T>
  std::vector<T> MicroBooNEHDF5Reader::ReadDatasetSlab(const H5::Group& group,
                                                       const std::string& datasetName,
                                                       const H5::PredType& dataType,
                                                       const hsize_t startRow,
                                                       const hsize_t numberOfRows,
                                                       const hsize_t numberOfColumns)
  {
    H5::DataSet dataset = group.openDataSet(datasetName);
    H5::DataSpace fileSpace = dataset.getSpace();

    const hsize_t offset[2] = {startRow, 0};
    const hsize_t count[2] = {numberOfRows, numberOfColumns};

    fileSpace.selectHyperslab(H5S_SELECT_SET, count, offset);

    const hsize_t memoryDimensions[1] = {numberOfRows * numberOfColumns};
    H5::DataSpace memorySpace(1, memoryDimensions);

    std::vector<T> data(numberOfRows * numberOfColumns);

    dataset.read(data.data(), dataType, memorySpace, fileSpace);

    return data;
  }

} // namespace lar_open_data_reco
