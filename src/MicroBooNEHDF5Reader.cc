/**
 *  @file   LArOpenDataReco/src/MicroBooNEHDF5Reader.cc
 * 
 *  @brief  Implementation file for MicroBooNEHDF5Reader
 * 
 *  $Log: $
 */
#include <iostream>
#include <string>
#include <vector>

#include "Pandora/PandoraEnumeratedTypes.h"

#include "MicroBooNEHDF5Reader.h"
#include "MicroBooNEHelper.h"

using namespace pandora;

namespace lar_open_data_reco
{

MicroBooNEHDF5Reader::MicroBooNEHDF5Reader(
    const std::string fileName, const int nEventsToProcess, const unsigned int nEventsToSkip, const Pandora *pPandora) :
    m_h5File(fileName, H5F_ACC_RDONLY),
    m_nEventsToProcess(nEventsToProcess),
    m_nEventsToSkip(nEventsToSkip),
    m_pPandora(pPandora)
{
}

//-----------------------------------------------------------------------------------------------------------------------------------------

std::vector<InputEvent> MicroBooNEHDF5Reader::ReadAllEvents()
{
    H5::Group eventGroup = m_h5File.openGroup("event_table");

    const std::vector<int> eventIds(this->ReadDataset<int>(eventGroup, "event_id", H5::PredType::NATIVE_INT));
    const unsigned int nEvents(eventIds.size() / 3);

    H5::Group wireHitGroup = m_h5File.openGroup("hit_table");
    // This gives us the number of hits per event:
    // - Even indices give the event number, and odd, the number of hits
    const std::vector<int> wireHitSeqCnt(this->ReadDataset<int>(wireHitGroup, "event_id.seq_cnt", H5::PredType::NATIVE_INT));

    H5::Group opHitGroup = m_h5File.openGroup("ophit_table");
    // This gives us the number of hits per event:
    // - Even indices give the event number, and odd, the number of hits
    const std::vector<int> opticalHitSeqCnt(this->ReadDataset<int>(opHitGroup, "event_id.seq_cnt", H5::PredType::NATIVE_INT));

    H5::Group edepGroup = m_h5File.openGroup("edep_table");
    // This gives us the number of hits per event:
    // - Even indices give the event number, and odd, the number of hits
    const std::vector<int> edepSeqCnt(this->ReadDataset<int>(edepGroup, "event_id.seq_cnt", H5::PredType::NATIVE_INT));

    H5::Group mcParticleGroup = m_h5File.openGroup("particle_table");
    // This gives us the number of mc particles per event:
    // - Even indices give the event number, and odd, the number of mc particles
    const std::vector<int> mcParticleSeqCnt(this->ReadDataset<int>(mcParticleGroup, "event_id.seq_cnt", H5::PredType::NATIVE_INT));

    this->BuildTableLookupMaps(nEvents, wireHitSeqCnt, opticalHitSeqCnt, edepSeqCnt, mcParticleSeqCnt);

    std::vector<InputEvent> allEvents;

    if (m_nEventsToProcess < 0)
    {
        m_nEventsToProcess = nEvents;
        m_nEventsToSkip = 0;
    }
    else if ((m_nEventsToSkip + m_nEventsToProcess) > nEvents)
    {
        std::cout << "Offset plus requested number of events is larger than number of events... "
                     "returning no events"
                  << std::endl;
        return std::vector<InputEvent>();
    }

    for (unsigned int e = m_nEventsToSkip; e < (m_nEventsToProcess + m_nEventsToSkip); ++e)
    {
        InputEvent event(this->ReadEvent(e));
        event.SetEventHeader(eventIds.at((3 * e)), eventIds.at((3 * e) + 1), eventIds.at((3 * e) + 2));
        allEvents.emplace_back(event);
    }
    return allEvents;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

void MicroBooNEHDF5Reader::BuildTableLookupMaps(const unsigned int nEvents, const std::vector<int> &wireHitTableIndex,
    const std::vector<int> &opticalHitTableIndex, const std::vector<int> &edepTableIndex, const std::vector<int> &mcParticleTableIndex)
{
    // Build separate vectors in case some events have no wire hits
    std::vector<int> wireHitTableEvents, wireHitTableRows;
    for (unsigned int index = 0; index < wireHitTableIndex.size(); ++index)
    {
        const int value{wireHitTableIndex.at(index)};
        if (index % 2 == 0)
            wireHitTableEvents.emplace_back(value);
        else
            wireHitTableRows.emplace_back(value);
    }

    unsigned int hitOffset{0};
    for (unsigned int index = 0; index < wireHitTableEvents.size(); ++index)
    {
        const unsigned int nHits(wireHitTableRows.at(index));
        m_wireHitTableLookupMap[wireHitTableEvents.at(index)] = std::make_pair(hitOffset, nHits);
        hitOffset += nHits;
    }

    // Build separate vectors in case some events have no optical hits
    std::vector<int> opticalHitTableEvents, opticalHitTableRows;
    for (unsigned int index = 0; index < opticalHitTableIndex.size(); ++index)
    {
        const int value{opticalHitTableIndex.at(index)};
        if (index % 2 == 0)
            opticalHitTableEvents.emplace_back(value);
        else
            opticalHitTableRows.emplace_back(value);
    }

    unsigned int opticalHitOffset{0};
    for (unsigned int index = 0; index < opticalHitTableEvents.size(); ++index)
    {
        const unsigned int nHits(opticalHitTableRows.at(index));
        m_opticalHitTableLookupMap[opticalHitTableEvents.at(index)] = std::make_pair(opticalHitOffset, nHits);
        opticalHitOffset += nHits;
    }

    // Build separate vectors in case some events have no edeps
    std::vector<int> edepTableEvents, edepTableRows;
    for (unsigned int index = 0; index < edepTableIndex.size(); ++index)
    {
        const int value{edepTableIndex.at(index)};
        if (index % 2 == 0)
            edepTableEvents.emplace_back(value);
        else
            edepTableRows.emplace_back(value);
    }

    unsigned int edepOffset{0};
    for (unsigned int index = 0; index < edepTableEvents.size(); ++index)
    {
        const unsigned int nEdeps(edepTableRows.at(index));
        m_edepTableLookupMap[edepTableEvents.at(index)] = std::make_pair(edepOffset, nEdeps);
        edepOffset += nEdeps;
    }

    // Build separate vectors in case some events have no mc particles
    std::vector<int> mcParticleTableEvents, mcParticleTableRows;
    for (unsigned int index = 0; index < mcParticleTableIndex.size(); ++index)
    {
        const int value{mcParticleTableIndex.at(index)};
        if (index % 2 == 0)
            mcParticleTableEvents.emplace_back(value);
        else
            mcParticleTableRows.emplace_back(value);
    }

    unsigned int mcParticleOffset{0};
    for (unsigned int index = 0; index < mcParticleTableEvents.size(); ++index)
    {
        const unsigned int nMCParticles(mcParticleTableRows.at(index));
        m_mcParticleTableLookupMap[mcParticleTableEvents.at(index)] = std::make_pair(mcParticleOffset, nMCParticles);
        mcParticleOffset += nMCParticles;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------

InputEvent MicroBooNEHDF5Reader::ReadEvent(const unsigned int eventNumber) const
{
    InputEvent event;

    if (!m_wireHitTableLookupMap.count(eventNumber))
    {
        std::cout << "MicroBooNEHDF5Reader: event has no hits, moving on" << std::endl;
        return event;
    }

    std::vector<InputWireHit> wireHits(this->ReadWireHits(eventNumber));
    event.AddWireHits(wireHits);

    std::vector<InputOpticalHit> opticalHits(this->ReadOpticalHits(eventNumber, wireHits.size()));
    event.AddOpticalHits(opticalHits);

    InputMCParticle neutrino(this->ReadNeutrino(eventNumber, event));
    event.AddMCParticle(neutrino);

    if (m_mcParticleTableLookupMap.count(eventNumber))
    {
        std::vector<InputMCParticle> mcParticles(this->ReadMCParticles(eventNumber));
        event.AddMCParticles(mcParticles);
    }
    return event;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

std::vector<InputWireHit> MicroBooNEHDF5Reader::ReadWireHits(const unsigned int eventNumber) const
{
    // Read the required hit information
    H5::Group hitGroup = m_h5File.openGroup("hit_table");
    const unsigned int hitOffset(m_wireHitTableLookupMap.at(eventNumber).first);
    const unsigned int nHits(m_wireHitTableLookupMap.at(eventNumber).second);
    const std::vector<int> ids(this->ReadDatasetSlab<int>(hitGroup, "hit_id", H5::PredType::NATIVE_INT, hitOffset, nHits, 1));
    const std::vector<int> views(this->ReadDatasetSlab<int>(hitGroup, "local_plane", H5::PredType::NATIVE_INT, hitOffset, nHits, 1));
    const std::vector<int> wires(this->ReadDatasetSlab<int>(hitGroup, "local_wire", H5::PredType::NATIVE_INT, hitOffset, nHits, 1));
    const std::vector<float> times(this->ReadDatasetSlab<float>(hitGroup, "local_time", H5::PredType::NATIVE_FLOAT, hitOffset, nHits, 1));
    const std::vector<float> widths(this->ReadDatasetSlab<float>(hitGroup, "rms", H5::PredType::NATIVE_FLOAT, hitOffset, nHits, 1));
    const std::vector<float> charges(this->ReadDatasetSlab<float>(hitGroup, "integral", H5::PredType::NATIVE_FLOAT, hitOffset, nHits, 1));

    // Use the edep table to link MC particles to hits - make sure we have edeps before attempting to load
    H5::Group edepGroup = m_h5File.openGroup("edep_table");
    const unsigned int edepOffset(m_edepTableLookupMap.count(eventNumber) ? m_edepTableLookupMap.at(eventNumber).first : 0);
    const unsigned int nEdeps(m_edepTableLookupMap.count(eventNumber) ? m_edepTableLookupMap.at(eventNumber).second : 0);
    const std::vector<int> edepHitIds(this->ReadDatasetSlab<int>(edepGroup, "hit_id", H5::PredType::NATIVE_INT, edepOffset, nEdeps, 1));
    const std::vector<int> edepG4Ids(this->ReadDatasetSlab<int>(edepGroup, "g4_id", H5::PredType::NATIVE_INT, edepOffset, nEdeps, 1));
    const std::vector<float> fractions(this->ReadDatasetSlab<float>(edepGroup, "energy_fraction", H5::PredType::NATIVE_FLOAT, edepOffset, nEdeps, 1));

    std::map<unsigned int, std::vector<float>> hitEnergyFractionMap;
    std::map<unsigned int, std::vector<unsigned int>> hitG4IdMap;
    for (unsigned int i = 0; i < nEdeps; ++i)
    {
        hitEnergyFractionMap[edepHitIds.at(i)].emplace_back(fractions.at(i));
        hitG4IdMap[edepHitIds.at(i)].emplace_back(edepG4Ids.at(i));
    }

    std::vector<InputWireHit> hits;
    for (unsigned int h = 0; h < wires.size(); ++h)
    {
        InputWireHit hit(h, static_cast<HitType>(views[h] + 4), wires[h], times[h], widths[h], charges[h]);

        // Look for truth contribution information
        if (hitG4IdMap.count(h))
            for (unsigned int i = 0; i < hitG4IdMap.at(h).size(); ++i)
                hit.AddMCParticleContribution(hitG4IdMap.at(h).at(i), hitEnergyFractionMap.at(h).at(i));

        hits.emplace_back(hit);
    }

    return hits;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

std::vector<InputOpticalHit> MicroBooNEHDF5Reader::ReadOpticalHits(const unsigned int eventNumber, const unsigned int nWireHits) const
{
    // Read the required hit information
    H5::Group opHitGroup = m_h5File.openGroup("ophit_table");
    const unsigned int hitOffset(m_opticalHitTableLookupMap.at(eventNumber).first);
    const unsigned int nHits(m_opticalHitTableLookupMap.at(eventNumber).second);
    const std::vector<int> ids(this->ReadDatasetSlab<int>(opHitGroup, "hit_id", H5::PredType::NATIVE_INT, hitOffset, nHits, 1));
    const std::vector<float> peakTimes(this->ReadDatasetSlab<float>(opHitGroup, "peaktime", H5::PredType::NATIVE_FLOAT, hitOffset, nHits, 1));
    const std::vector<float> widths(this->ReadDatasetSlab<float>(opHitGroup, "width", H5::PredType::NATIVE_FLOAT, hitOffset, nHits, 1));
    const std::vector<int> wires(this->ReadDatasetSlab<int>(opHitGroup, "wire_pos", H5::PredType::NATIVE_INT, hitOffset, nHits, 3));
    const std::vector<float> charges(this->ReadDatasetSlab<float>(opHitGroup, "pe", H5::PredType::NATIVE_FLOAT, hitOffset, nHits, 1));

    std::vector<InputOpticalHit> hits;
    for (unsigned int h = 0; h < nHits; ++h)
    {
        CartesianVector pos(MicroBooNEHelper::GetOpticalHitXYZ(m_pPandora, wires.at((3 * h)), wires.at((3 * h) + 1), wires.at((3 * h) + 2)));
        hits.emplace_back(InputOpticalHit(ids.at(h) + nWireHits, pos, peakTimes.at(h), widths.at(h), charges.at(h)));
    }

    return hits;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

InputMCParticle MicroBooNEHDF5Reader::ReadNeutrino(const unsigned int eventNumber, InputEvent &event) const
{
    // The neutrino truth information is stored in the event table
    H5::Group eventGroup = m_h5File.openGroup("event_table");

    // Charged- vs neutral-current is stored in the event
    const std::vector<int> isCC(this->ReadDatasetSlab<int>(eventGroup, "is_cc", H5::PredType::NATIVE_INT, eventNumber, 1, 1));
    event.SetIsCC(static_cast<bool>(isCC.at(0)));

    // Get the neutrino information to construct an InputMCParticle
    const std::vector<int> nuPdg(this->ReadDatasetSlab<int>(eventGroup, "nu_pdg", H5::PredType::NATIVE_INT, eventNumber, 1, 1));
    const std::vector<float> nuVtx(this->ReadDatasetSlab<float>(eventGroup, "nu_vtx_corr", H5::PredType::NATIVE_FLOAT, eventNumber, 1, 3));
    const std::vector<float> nuEnergy(this->ReadDatasetSlab<float>(eventGroup, "nu_energy", H5::PredType::NATIVE_FLOAT, eventNumber, 1, 1));
    InputMCParticle mcNeutrino(0, 10000, nuPdg.at(0), CartesianVector(-999.f, -999.f, -999.f),
        CartesianVector(nuVtx.at(0), nuVtx.at(1), nuVtx.at(2)), nuEnergy.at(0));
    return mcNeutrino;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

std::vector<InputMCParticle> MicroBooNEHDF5Reader::ReadMCParticles(const unsigned int eventNumber) const
{
    const unsigned int mcParticleOffset(m_mcParticleTableLookupMap.at(eventNumber).first);
    const unsigned int nMCParticles(m_mcParticleTableLookupMap.at(eventNumber).second);

    H5::Group mcParticleGroup = m_h5File.openGroup("particle_table");

    const std::vector<int> ids(this->ReadDatasetSlab<int>(mcParticleGroup, "g4_id", H5::PredType::NATIVE_INT, mcParticleOffset, nMCParticles, 1));
    const std::vector<int> parent_ids(
        this->ReadDatasetSlab<int>(mcParticleGroup, "parent_id", H5::PredType::NATIVE_INT, mcParticleOffset, nMCParticles, 1));
    const std::vector<int> pdgs(this->ReadDatasetSlab<int>(mcParticleGroup, "g4_pdg", H5::PredType::NATIVE_INT, mcParticleOffset, nMCParticles, 1));
    const std::vector<float> vtxs(
        this->ReadDatasetSlab<float>(mcParticleGroup, "start_position_corr", H5::PredType::NATIVE_FLOAT, mcParticleOffset, nMCParticles, 3));
    const std::vector<float> ends(
        this->ReadDatasetSlab<float>(mcParticleGroup, "end_position_corr", H5::PredType::NATIVE_FLOAT, mcParticleOffset, nMCParticles, 3));
    const std::vector<float> moms(
        this->ReadDatasetSlab<float>(mcParticleGroup, "momentum", H5::PredType::NATIVE_FLOAT, mcParticleOffset, nMCParticles, 1));

    std::vector<InputMCParticle> mcParticles;
    for (unsigned int m = 0; m < nMCParticles; ++m)
    {
        const CartesianVector vtx(vtxs.at((3 * m)), vtxs.at((3 * m) + 1), vtxs.at((3 * m) + 2));
        const CartesianVector end(ends.at((3 * m)), ends.at((3 * m) + 1), ends.at((3 * m) + 2));
        mcParticles.emplace_back(InputMCParticle(ids.at(m), parent_ids.at(m), pdgs.at(m), vtx, end, moms.at(m)));
    }

    return mcParticles;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

template <typename T>
std::vector<T> MicroBooNEHDF5Reader::ReadDataset(const H5::Group &group, const std::string &datasetName, const H5::PredType &dataType) const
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

//-----------------------------------------------------------------------------------------------------------------------------------------

template <typename T>
std::vector<T> MicroBooNEHDF5Reader::ReadDatasetSlab(const H5::Group &group, const std::string &datasetName, const H5::PredType &dataType,
    const hsize_t startRow, const hsize_t numberOfRows, const hsize_t numberOfColumns) const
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
