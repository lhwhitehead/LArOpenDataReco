/**
 *  @file   LArOpenDataReco/include/InputEvent.h
 * 
 *  @brief  Header file for InputEvent.
 * 
 *  $Log: $
 */
#ifndef INPUT_EVENT_H
#define INPUT_EVENT_H 1

#include "InputHit2D.h"
#include "InputMCParticle.h"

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
     *  @brief  Add a hit to the event
     *
     *  @param  hit the hit to add
     */     
    void AddHit(InputHit2D hit);

    /**
     *  @brief  Get the hits from the event
     *
     *  @return the vector of hits 
     */     
    std::vector<InputHit2D> GetHits() const;
    
    /**
     *  @brief  Add an mc particle to the event
     *
     *  @param  mcParticle the m particle to add
     */     
    void AddMCParticle(InputMCParticle mcParticle);

    /**
     *  @brief  Get the mc particles from the event
     *
     *  @return the vector of mc particles
     */     
    std::vector<InputMCParticle> GetMCParticles() const;

private:
    std::vector<InputHit2D> m_hits;              ///< The hits in the event
    std::vector<InputMCParticle> m_mcParticles;  ///< The mc particles in the event
};

inline void InputEvent::AddHit(InputHit2D hit)
{
    m_hits.emplace_back(hit);
}

inline std::vector<InputHit2D> InputEvent::GetHits() const
{
    return m_hits;
}

} // namespace lar_open_data_reco

#endif // #ifndef INPUT_EVENT_H
