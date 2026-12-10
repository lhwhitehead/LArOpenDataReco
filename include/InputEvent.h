/**
 *  @file   LArOpenDataReco/include/InputEvent.h
 * 
 *  @brief  Header file for InputEvent.
 * 
 *  $Log: $
 */
#ifndef INPUT_EVENT_H
#define INPUT_EVENT_H 1

#include "InputMCParticle.h"
#include "InputOpticalHit.h"
#include "InputWireHit.h"

namespace lar_open_data_reco
{

/**
 *  @brief Class InputEvent to store events read from the HDF5 files
 */
class InputEvent
{
public:
    /**
     *  @brief Default constructor
     */
    InputEvent();

    /**
     *  @brief  Set the event information
     *
     *  @param  run the run number
     *  @param  subrun the subrun number
     *  @param  event the event number
     */
    void SetEventHeader(const unsigned int run, const unsigned int subrun, const unsigned int event);

    /**
     *  @brief  Get the run number
     *
     *  @return the run number
     */
    unsigned int GetRunNumber() const;

    /**
     *  @brief  Get the subrun number
     *
     *  @return the subrun number
     */
    unsigned int GetSubrunNumber() const;

    /**
     *  @brief  Get the event number
     *
     *  @return the event number
     */
    unsigned int GetEventNumber() const;

    /**
     *  @brief  Add a wire hit to the event
     *
     *  @param  hit the wire hit to add
     */
    void AddWireHit(const InputWireHit &hit);

    /**
     *  @brief  Add a vector of wire hits to the event
     *
     *  @param  hits the wire hits to add
     */
    void AddWireHits(const std::vector<InputWireHit> &hits);

    /**
     *  @brief  Get the wire hits from the event
     *
     *  @return the vector of wire hits 
     */
    std::vector<InputWireHit> GetWireHits() const;

    /**
     *  @brief  Add an optical hit to the event
     *
     *  @param  hit the optical hit to add
     */
    void AddOpticalHit(const InputOpticalHit &hit);

    /**
     *  @brief  Add a vector of optical hits to the event
     *
     *  @param  hits the optical hits to add
     */
    void AddOpticalHits(const std::vector<InputOpticalHit> &hits);

    /**
     *  @brief  Get the optical hits from the event
     *
     *  @return the vector of optical hits 
     */
    std::vector<InputOpticalHit> GetOpticalHits() const;

    /**
     *  @brief  Add an mc particle to the event
     *
     *  @param  mcParticle the mc particle to add
     */
    void AddMCParticle(const InputMCParticle &mcParticle);

    /**
     *  @brief  Add mc particles to the event
     *
     *  @param  mcParticles the mc particles to add
     */
    void AddMCParticles(const std::vector<InputMCParticle> &mcParticle);

    /**
     *  @brief  Get the mc particles from the event
     *
     *  @return the vector of mc particles
     */
    std::vector<InputMCParticle> GetMCParticles() const;

    /**
     *  @brief  Set the CC status
     *
     *  @param  isCC whether the event is CC or not
     */
    void SetIsCC(const bool isCC);

    /**
     *  @brief  Is the event CC or not
     *
     *  @return whether it is a CC event or not
     */
    bool GetIsCC() const;

private:
    unsigned int m_run;                         ///< The run number
    unsigned int m_subrun;                      ///< The subrun number
    unsigned int m_event;                       ///< The event number
    std::vector<InputWireHit> m_wireHits;       ///< The wire hits in the event
    std::vector<InputOpticalHit> m_opticalHits; ///< The optical hits in the event
    std::vector<InputMCParticle> m_mcParticles; ///< The mc particles in the event
    bool m_isCC;                                ///< Is this a charged-current event?
};

//-----------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------

inline void InputEvent::SetEventHeader(const unsigned int run, const unsigned int subrun, const unsigned int event)
{
    m_run = run;
    m_subrun = subrun;
    m_event = event;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline unsigned int InputEvent::GetRunNumber() const
{
    return m_run;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline unsigned int InputEvent::GetSubrunNumber() const
{
    return m_subrun;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline unsigned int InputEvent::GetEventNumber() const
{
    return m_event;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline void InputEvent::AddWireHit(const InputWireHit &hit)
{
    m_wireHits.emplace_back(hit);
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline void InputEvent::AddWireHits(const std::vector<InputWireHit> &hits)
{
    m_wireHits.insert(m_wireHits.end(), hits.begin(), hits.end());
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline std::vector<InputWireHit> InputEvent::GetWireHits() const
{
    return m_wireHits;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline void InputEvent::AddOpticalHit(const InputOpticalHit &hit)
{
    m_opticalHits.emplace_back(hit);
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline void InputEvent::AddOpticalHits(const std::vector<InputOpticalHit> &hits)
{
    m_opticalHits.insert(m_opticalHits.end(), hits.begin(), hits.end());
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline std::vector<InputOpticalHit> InputEvent::GetOpticalHits() const
{
    return m_opticalHits;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline void InputEvent::AddMCParticle(const InputMCParticle &mcParticle)
{
    m_mcParticles.emplace_back(mcParticle);
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline void InputEvent::AddMCParticles(const std::vector<InputMCParticle> &mcParticles)
{
    m_mcParticles.insert(m_mcParticles.end(), mcParticles.begin(), mcParticles.end());
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline std::vector<InputMCParticle> InputEvent::GetMCParticles() const
{
    return m_mcParticles;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline void InputEvent::SetIsCC(const bool isCC)
{
    m_isCC = isCC;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

inline bool InputEvent::GetIsCC() const
{
    return m_isCC;
}

} // namespace lar_open_data_reco

#endif // #ifndef INPUT_EVENT_H
