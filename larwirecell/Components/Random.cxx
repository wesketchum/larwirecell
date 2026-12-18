#include "Random.h"

#include "WireCellGen/Random.h"
#include "WireCellUtil/NamedFactory.h"

#include "art/Framework/Principal/Event.h"

#include <iostream>

WIRECELL_FACTORY(wclsRandom,
                 wcls::Random,
                 wcls::IArtEventVisitor,
                 WireCell::IRandom,
                 WireCell::IConfigurable)

using namespace wcls;

Random::Random()
{
  seed({});
}

Random::~Random() {}

WireCell::Configuration Random::default_configuration() const
{
  WireCell::Configuration cfg;
  cfg["generator"] = m_generator; // as for the WCT Random: "default" or "twister"
  cfg["seeds"] = Json::arrayValue; // appended to the run, subrun and event numbers
  return cfg;
}

void Random::configure(const WireCell::Configuration& cfg)
{
  m_generator = cfg["generator"].asString();
  m_seeds.clear();
  for (auto const& jseed : cfg["seeds"]) {
    m_seeds.push_back(jseed.asUInt());
  }
  // Until the first event: the configured seeds alone.
  seed(m_seeds);
}

void Random::seed(const std::vector<unsigned int>& seeds)
{
  auto rng = std::make_unique<WireCell::Gen::Random>(m_generator, seeds);
  WireCell::Configuration cfg;
  cfg["generator"] = m_generator;
  cfg["seeds"] = Json::arrayValue;
  for (auto s : seeds) {
    cfg["seeds"].append(s);
  }
  rng->configure(cfg);
  m_rngs.push_back(std::move(rng));
}

void Random::visit(art::Event& event)
{
  std::vector<unsigned int> seeds{static_cast<unsigned int>(event.run()),
                                  static_cast<unsigned int>(event.subRun()),
                                  static_cast<unsigned int>(event.event())};
  seeds.insert(seeds.end(), m_seeds.begin(), m_seeds.end());
  seed(seeds);
  std::string text;
  for (auto s : seeds) {
    text += " " + std::to_string(s);
  }
  // As the WCLS tool reports its inputers: the art message service may drop information messages.
  std::cerr << "wclsRandom: seeded for this event with" << text << "\n";
}

int Random::binomial(int max, double prob)
{
  return m_rngs.back()->binomial(max, prob);
}
WireCell::IRandom::int_func Random::make_binomial(int max, double prob)
{
  return m_rngs.back()->make_binomial(max, prob);
}
int Random::poisson(double mean)
{
  return m_rngs.back()->poisson(mean);
}
WireCell::IRandom::int_func Random::make_poisson(double mean)
{
  return m_rngs.back()->make_poisson(mean);
}
double Random::normal(double mean, double sigma)
{
  return m_rngs.back()->normal(mean, sigma);
}
WireCell::IRandom::double_func Random::make_normal(double mean, double sigma)
{
  return m_rngs.back()->make_normal(mean, sigma);
}
double Random::uniform(double begin, double end)
{
  return m_rngs.back()->uniform(begin, end);
}
WireCell::IRandom::double_func Random::make_uniform(double begin, double end)
{
  return m_rngs.back()->make_uniform(begin, end);
}
double Random::exponential(double mean)
{
  return m_rngs.back()->exponential(mean);
}
WireCell::IRandom::double_func Random::make_exponential(double mean)
{
  return m_rngs.back()->make_exponential(mean);
}
int Random::range(int first, int last)
{
  return m_rngs.back()->range(first, last);
}
WireCell::IRandom::int_func Random::make_range(int first, int last)
{
  return m_rngs.back()->make_range(first, last);
}
