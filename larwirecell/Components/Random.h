/** wcls::Random
 *
 *  A WCT IRandom that is seeded anew at every art event from the event's run,
 *  subrun and event numbers, followed by the configured "seeds".  The WCT
 *  "Random" component is seeded once per process from fixed numbers, so every
 *  job, and every process of a job split over several processes, starts the
 *  same sequence.  With this one, two processes get the same sequence only for
 *  the same event and the same "seeds", which makes a job reproducible.
 *
 *  Use it in place of "Random":
 *
 *     { type: "wclsRandom", name: "", data: { generator: "default", seeds: [0] } }
 *
 *  and name it FIRST in the "inputers" of the WCLS tool ("wclsRandom:" for an
 *  empty name), so it is seeded before any other component sees the event.
 *  Give processes that simulate different parts of one event different "seeds".
 *
 *  The numbers are drawn by a WCT "Random" made for each event.
 */
#ifndef LARWIRECELL_COMPONENTS_RANDOM_H
#define LARWIRECELL_COMPONENTS_RANDOM_H

#include "WireCellIface/IConfigurable.h"
#include "WireCellIface/IRandom.h"
#include "larwirecell/Interfaces/IArtEventVisitor.h"

#include <memory>
#include <string>
#include <vector>

namespace wcls {

  class Random : public IArtEventVisitor,
                 public WireCell::IRandom,
                 public WireCell::IConfigurable {
  public:
    Random();
    virtual ~Random();

    /// IArtEventVisitor
    virtual void visit(art::Event& event);

    /// IConfigurable
    virtual void configure(const WireCell::Configuration& cfg);
    virtual WireCell::Configuration default_configuration() const;

    /// IRandom
    virtual int binomial(int max, double prob);
    virtual int_func make_binomial(int max, double prob);
    virtual int poisson(double mean);
    virtual int_func make_poisson(double mean);
    virtual double normal(double mean, double sigma);
    virtual double_func make_normal(double mean, double sigma);
    virtual double uniform(double begin, double end);
    virtual double_func make_uniform(double begin, double end);
    virtual double exponential(double mean);
    virtual double_func make_exponential(double mean);
    virtual int range(int first, int last);
    virtual int_func make_range(int first, int last);

  private:
    void seed(const std::vector<unsigned int>& seeds);

    std::string m_generator{"default"};
    std::vector<unsigned int> m_seeds;
    // The generator of the current event is the last one.  Those of earlier
    // events are kept: a function a user got from make_*() draws from the
    // generator it was made with.
    std::vector<std::unique_ptr<WireCell::IRandom>> m_rngs;
  };

} // namespace wcls

#endif
