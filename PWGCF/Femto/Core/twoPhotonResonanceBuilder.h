// Copyright 2019-2025 CERN and copyright holders of ALICE O2.
// See https://alice-o2.web.cern.ch/copyright for details of the copyright holders.
// All rights not expressly granted are reserved.
//
// This software is distributed under the terms of the GNU General Public
// License v3 (GPL Version 3), copied verbatim in the file "COPYING".
//
// In applying this license CERN does not waive the privileges and immunities
// granted to it by virtue of its status as an Intergovernmental Organization
// or submit itself to any jurisdiction.

/// \file twoPhotonResonanceBuilder.h
/// \brief two photon resonance builder (pi0, eta, ... -> gamma gamma)
/// \author Anton Riedel, TU München, anton.riedel@tum.de

#ifndef PWGCF_FEMTO_CORE_TWOPHOTONRESONANCEBUILDER_H_
#define PWGCF_FEMTO_CORE_TWOPHOTONRESONANCEBUILDER_H_

#include "PWGCF/Femto/Core/dataTypes.h"
#include "PWGCF/Femto/Core/femtoUtils.h"
#include "PWGCF/Femto/Core/modes.h"
#include "PWGCF/Femto/DataModel/FemtoTables.h"

#include "Common/Core/RecoDecay.h"

#include <CommonConstants/MathConstants.h>
#include <CommonConstants/PhysicsConstants.h>
#include <Framework/ASoAHelpers.h>
#include <Framework/AnalysisHelpers.h>
#include <Framework/Configurable.h>
#include <Framework/Logger.h>

#include <Math/Vector4D.h> // IWYU pragma: keep (do not replace with Math/Vector4Dfwd.h)
#include <Math/Vector4Dfwd.h>
#include <TPDGCode.h>

#include <string>

namespace o2::analysis::femto::twophotonresonancebuilder
{
template <auto& Prefix>
struct ConfTwoPhotonResonanceFilters : o2::framework::ConfigurableGroup {
  std::string prefix = Prefix;
  o2::framework::Configurable<float> ptMin{"ptMin", 0.f, "Minimum pT"};
  o2::framework::Configurable<float> ptMax{"ptMax", 10.f, "Maximum pT"};
  o2::framework::Configurable<float> etaMin{"etaMin", -0.9f, "Minimum eta"};
  o2::framework::Configurable<float> etaMax{"etaMax", 0.9f, "Maximum eta"};
  o2::framework::Configurable<float> phiMin{"phiMin", 0.f, "Minimum phi"};
  o2::framework::Configurable<float> phiMax{"phiMax", 1.f * o2::constants::math::TwoPI, "Maximum phi"};
  o2::framework::Configurable<float> massMin{"massMin", 0.f, "Minimum invariant mass for the resonance"};
  o2::framework::Configurable<float> massMax{"massMax", 1.f, "Maximum invariant mass for the resonance"};
};
constexpr const char PrefixPi0Filters[] = "Pi0Filters1";
constexpr const char PrefixEtaFilters[] = "EtaFilters1";

using ConfPi0Filters = ConfTwoPhotonResonanceFilters<PrefixPi0Filters>;
using ConfEtaFilters = ConfTwoPhotonResonanceFilters<PrefixEtaFilters>;

// selection used downstream (QA/pairing) to re-select already produced resonances by mass window +
// daughter mask. unlike TWOTRACKRESONANCE_DEFAULT_SELECTION there is no pos/neg split and no
// momentum-threshold PID switch: photon daughters are unordered and have no momentum-dependent PID
// regime. there is also just a single dauMask (not one per leg): both legs are plain photons with
// the same selection requirement, so the candidate only ever stores/needs the AND of both legs'
// masks (see femtotwophotonresonances::MaskDau in FemtoTables.h) -- no per-leg distinction to select on.
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define TWOPHOTONRESONANCE_DEFAULT_SELECTION(defaultMassMin, defaultMassMax, defaultPdgCodeAbs)                                                                                                       \
  o2::framework::Configurable<float> ptMin{"ptMin", 0.f, "Minimum pT"};                                                                                                                               \
  o2::framework::Configurable<float> ptMax{"ptMax", 10.f, "Maximum pT"};                                                                                                                              \
  o2::framework::Configurable<float> etaMin{"etaMin", -0.9f, "Minimum eta"};                                                                                                                          \
  o2::framework::Configurable<float> etaMax{"etaMax", 0.9f, "Maximum eta"};                                                                                                                           \
  o2::framework::Configurable<float> phiMin{"phiMin", 0.f, "Minimum phi"};                                                                                                                            \
  o2::framework::Configurable<float> phiMax{"phiMax", 1.f * o2::constants::math::TwoPI, "Maximum phi"};                                                                                               \
  o2::framework::Configurable<float> massMin{"massMin", (defaultMassMin), "Minimum invariant mass for the resonance"};                                                                                \
  o2::framework::Configurable<float> massMax{"massMax", (defaultMassMax), "Maximum invariant mass for the resonance"};                                                                                \
  o2::framework::Configurable<int> pdgCodeAbs{"pdgCodeAbs", (defaultPdgCodeAbs), "Absolute PDG code of the resonance, used to set its mass for kstar/kt/mt (not the reconstructed two-photon mass)"}; \
  o2::framework::Configurable<datatypes::PhotonMaskType> dauMask{"dauMask", 0, "Bitmask required for both photon daughters"};

struct ConfPi0Selection : o2::framework::ConfigurableGroup {
  std::string prefix = std::string("Pi0Selection1");
  TWOPHOTONRESONANCE_DEFAULT_SELECTION(0.1f, 0.17f, kPi0)
};

struct ConfEtaSelection : o2::framework::ConfigurableGroup {
  std::string prefix = std::string("EtaSelection1");
  TWOPHOTONRESONANCE_DEFAULT_SELECTION(0.4f, 0.7f, o2::constants::physics::kEta)
};

#undef TWOPHOTONRESONANCE_DEFAULT_SELECTION

struct TwoPhotonResonanceBuilderProducts : o2::framework::ProducesGroup {
  o2::framework::Produces<o2::aod::FPi0s> producedPi0s;
  o2::framework::Produces<o2::aod::FPi0Masks> producedPi0Masks;
  o2::framework::Produces<o2::aod::FEtas> producedEtas;
  o2::framework::Produces<o2::aod::FEtaMasks> producedEtaMasks;
};

struct ConfTwoPhotonResonanceTables : o2::framework::ConfigurableGroup {
  std::string prefix = std::string("TwoPhotonResonanceTables");
  o2::framework::Configurable<int> producePi0s{"producePi0s", -1, "Produce Pi0s (-1: auto; 0 off; 1 on)"};
  o2::framework::Configurable<int> producePi0Masks{"producePi0Masks", -1, "Produce Pi0Masks (-1: auto; 0 off; 1 on)"};
  o2::framework::Configurable<int> produceEtas{"produceEtas", -1, "Produce Etas (-1: auto; 0 off; 1 on)"};
  o2::framework::Configurable<int> produceEtaMasks{"produceEtaMasks", -1, "Produce EtaMasks (-1: auto; 0 off; 1 on)"};
};

/// \brief Builder for resonances reconstructed from two PCM photons (pi0, eta, ... -> gamma gamma)
///
/// Unlike TwoTrackResonanceBuilder, there is no pos/neg daughter distinction (photons are their own
/// antiparticle) and no momentum-threshold PID switch (photon selection has no momentum-dependent PID
/// regime the way track PID does), so daughter combinatorics run over a single photon partition using
/// CombinationsStrictlyUpperIndexPolicy to avoid self-pairing/double-counting.
template <modes::TwoPhotonResonance resoType>
class TwoPhotonResonanceBuilder
{
 public:
  TwoPhotonResonanceBuilder() = default;
  ~TwoPhotonResonanceBuilder() = default;

  template <typename T1, typename T2, typename T3>
  void init(T1& confFilter, T2& confTable, T3& initContext)
  {
    mMassMin = confFilter.massMin.value;
    mMassMax = confFilter.massMax.value;
    mPtMin = confFilter.ptMin.value;
    mPtMax = confFilter.ptMax.value;
    mEtaMin = confFilter.etaMin.value;
    mEtaMax = confFilter.etaMax.value;
    mPhiMin = confFilter.phiMin.value;
    mPhiMax = confFilter.phiMax.value;

    if constexpr (modes::isEqual(resoType, modes::TwoPhotonResonance::kPi0)) {
      LOG(info) << "Initialize femto Pi0 builder...";
      mProducePi0s = utils::enableTable("FPi0s_001", confTable.producePi0s.value, initContext);
      mProducePi0Masks = utils::enableTable("FPi0Masks_001", confTable.producePi0Masks.value, initContext);
    }
    if constexpr (modes::isEqual(resoType, modes::TwoPhotonResonance::kEta)) {
      LOG(info) << "Initialize femto Eta builder...";
      mProduceEtas = utils::enableTable("FEtas_001", confTable.produceEtas.value, initContext);
      mProduceEtaMasks = utils::enableTable("FEtaMasks_001", confTable.produceEtaMasks.value, initContext);
    }

    if (mProducePi0s || mProducePi0Masks || mProduceEtas || mProduceEtaMasks) {
      mFillAnyTable = true;
    } else {
      LOG(info) << "No tables configured, Selection object will not be configured...";
      LOG(info) << "Initialization done...";
      return;
    }
    LOG(info) << "Initialization done...";
  }

  template <typename T1, typename T2, typename T3, typename T4>
  void fillResonances(T1 const& col, T2& resonanceProducts, T3& photonPartition, T4& cache)
  {
    if (!mFillAnyTable) {
      return;
    }
    auto photonSlice = photonPartition->sliceByCached(o2::aod::femtobase::stored::fColId, col.globalIndex(), cache);
    for (auto const& [dau1, dau2] : o2::soa::combinations(o2::soa::CombinationsStrictlyUpperIndexPolicy(photonSlice, photonSlice))) {
      this->fillResonance(col, dau1, dau2, resonanceProducts);
    }
  }

 private:
  template <typename T1, typename T2>
  void reconstructResonance(T1 const& dau1, T2 const& dau2)
  {
    ROOT::Math::PtEtaPhiMVector vecDau1{dau1.pt(), dau1.eta(), dau1.phi(), 0.f};
    ROOT::Math::PtEtaPhiMVector vecDau2{dau2.pt(), dau2.eta(), dau2.phi(), 0.f};
    ROOT::Math::PtEtaPhiMVector vecResonance = vecDau1 + vecDau2;

    mPt = vecResonance.Pt();
    mEta = vecResonance.Eta();
    mPhi = RecoDecay::constrainAngle(vecResonance.Phi());
    mMass = vecResonance.M();
  }

  [[nodiscard]] bool checkFilters() const
  {
    return ((mMass > mMassMin && mMass < mMassMax) &&
            (mPt > mPtMin && mPt < mPtMax) &&
            (mEta > mEtaMin && mEta < mEtaMax) &&
            (mPhi >= mPhiMin && mPhi < mPhiMax));
  }

  template <typename T1, typename T2, typename T3, typename T4>
  void fillResonance(T1 const& col, T2 const& dau1, T3 const& dau2, T4& resonanceProducts)
  {
    reconstructResonance(dau1, dau2);
    if (!checkFilters()) {
      return;
    }

    if constexpr (modes::isEqual(resoType, modes::TwoPhotonResonance::kPi0)) {
      if (mProducePi0s) {
        resonanceProducts.producedPi0s(col.globalIndex(),
                                       mPt,
                                       mEta,
                                       mPhi,
                                       mMass,
                                       dau1.globalIndex(),
                                       dau2.globalIndex());
      }
      if (mProducePi0Masks) {
        resonanceProducts.producedPi0Masks(dau1.mask() & dau2.mask());
      }
    }
    if constexpr (modes::isEqual(resoType, modes::TwoPhotonResonance::kEta)) {
      if (mProduceEtas) {
        resonanceProducts.producedEtas(col.globalIndex(),
                                       mPt,
                                       mEta,
                                       mPhi,
                                       mMass,
                                       dau1.globalIndex(),
                                       dau2.globalIndex());
      }
      if (mProduceEtaMasks) {
        resonanceProducts.producedEtaMasks(dau1.mask() & dau2.mask());
      }
    }
  }

  // cached kinematics of the resonance
  float mPt = 0;
  float mEta = 0;
  float mPhi = 0;
  float mMass = 0;

  float mMassMin = 0.f;
  float mMassMax = 0.f;
  float mPtMin = 0.f;
  float mPtMax = 0.f;
  float mEtaMin = 0.f;
  float mEtaMax = 0.f;
  float mPhiMin = 0.f;
  float mPhiMax = 0.f;

  bool mFillAnyTable = false;
  bool mProducePi0s = false;
  bool mProducePi0Masks = false;
  bool mProduceEtas = false;
  bool mProduceEtaMasks = false;
};

struct ConfTwoPhotonResonanceTablesDerivedToDerived : o2::framework::ConfigurableGroup {
  std::string prefix = std::string("TwoPhotonResonanceTables");
  o2::framework::Configurable<int> limitPi0{"limitPi0", 1, "Require at least this many pi0s in the collision. Set to 0 to skip pi0s entirely (not written to output)."};
  o2::framework::Configurable<int> limitEta{"limitEta", 1, "Require at least this many etas in the collision. Set to 0 to skip etas entirely (not written to output)."};
};

struct TwoPhotonResonanceBuilderDerivedToDerivedProducts : o2::framework::ProducesGroup {
  o2::framework::Produces<o2::aod::StoredFPi0s> producedPi0s;
  o2::framework::Produces<o2::aod::StoredFPi0Masks> producedPi0Masks;
  o2::framework::Produces<o2::aod::StoredFEtas> producedEtas;
  o2::framework::Produces<o2::aod::StoredFEtaMasks> producedEtaMasks;
};

class TwoPhotonResonanceBuilderDerivedToDerived
{
 public:
  template <typename T>
  void init(T& config)
  {
    mLimitPi0 = config.limitPi0.value;
    mLimitEta = config.limitEta.value;

    if (mLimitPi0 < 0 || mLimitEta < 0) {
      LOG(fatal) << "Two-photon resonance limits must be non-negative (got " << mLimitPi0 << " and " << mLimitEta << "). Breaking...";
    }
    if (mLimitPi0 == 0 && mLimitEta == 0) {
      LOG(fatal) << "Both Pi0 limit and Eta limit are 0. Breaking...";
    }
  }

  template <modes::TwoPhotonResonance resoType, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
  int64_t getNeutralDaughterIndex(T1 const& neutralDaughter, T2& neutralTrackProducts, T3 const& photon1, T3 const& photon2, T4& photonProducts, T5& photonBuilder, T6& collisionProducts)
  {
    return this->template fillNeutralTrack<resoType>(neutralDaughter, neutralTrackProducts, photon1, photon2, photonProducts, photonBuilder, collisionProducts);
  }

  /// Fill a neutral track into the output table, or return its index if it was already filled.
  /// \return index of the track in the produced track table
  template <modes::TwoPhotonResonance resoType, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
  int64_t fillNeutralTrack(T1 const& neutralTrack, T2& neutralTrackProducts, T3 const& photon1, T3 const& photon2, T4& photonProducts, T5& photonBuilder, T6& collisionProducts)
  {
    auto index = utils::getIndex(neutralTrack.globalIndex(), indexMap);
    if (index) { // protect against double filling
      return index.value();
    }

    int64_t dau1Index = photonBuilder.getDaughterIndex(photon1, photonProducts, collisionProducts);
    int64_t dau2Index = photonBuilder.getDaughterIndex(photon2, photonProducts, collisionProducts);
    int64_t idx = 0;

    if constexpr (modes::isEqual(resoType, modes::TwoPhotonResonance::kPi0)) {
      neutralTrackProducts.producedPi0s(collisionProducts.producedCollision.lastIndex(),
                                          neutralTrack.pt(),
                                          neutralTrack.eta(),
                                          neutralTrack.phi(),
                                          neutralTrack.mass(),
                                          dau1Index,
                                          dau2Index);
      neutralTrackProducts.producedPi0Masks(neutralTrack.maskDau());
      idx = neutralTrackProducts.producedPi0s.lastIndex();
    }

    if constexpr (modes::isEqual(resoType, modes::TwoPhotonResonance::kEta)) {
      neutralTrackProducts.producedEtas(collisionProducts.producedCollision.lastIndex(),
                                          neutralTrack.pt(),
                                          neutralTrack.eta(),
                                          neutralTrack.phi(),
                                          neutralTrack.mass(),
                                          dau1Index,
                                          dau2Index);
      neutralTrackProducts.producedEtaMasks(neutralTrack.maskDau());
      idx = neutralTrackProducts.producedEtas.lastIndex();
    }
    indexMap.emplace(neutralTrack.globalIndex(), idx);
    return idx;
  }

  template <typename T1, typename T2, typename T3, typename T4>
  bool collisionHasTooFewPi0s(T1 const& col, T2 const& /*pi0Table*/, T3& partitionPi0, T4& cache)
  {
    if (mLimitPi0 == 0) { // Pi0s disabled, cannot reject on them
      return false;
    }
    auto pi0Slice = partitionPi0->sliceByCached(o2::aod::femtobase::stored::fColId, col.globalIndex(), cache);
    return pi0Slice.size() < static_cast<int64_t>(mLimitPi0);
  }

  template <typename T1, typename T2, typename T3, typename T4>
  bool collisionHasTooFewEtas(T1 const& col, T2 const& /*etaTable*/, T3& partitionEta, T4& cache)
  {
    if (mLimitEta == 0) { // Etas disabled, cannot reject on them
      return false;
    }
    auto etaSlice = partitionEta->sliceByCached(o2::aod::femtobase::stored::fColId, col.globalIndex(), cache);
    return etaSlice.size() < static_cast<int64_t>(mLimitEta);
  }

  template <typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7, typename T8, typename T9>
  void processPi0s(T1 const& col, T2 const& /*pi0Table*/, T3 const& oldPhotonTable, T4& partitionPi0, T5& photonBuilder, T6& cache, T7& newPi0Table, T8& newPhotonTable, T9& newCollisionTable)
  {
    if (mLimitPi0 == 0) { // Pi0s disabled
      return;
    }

    auto pi0Slice = partitionPi0->sliceByCached(o2::aod::femtobase::stored::fColId, col.globalIndex(), cache);

    for (auto const& pi0 : pi0Slice) {
      auto dau1 = oldPhotonTable.rawIteratorAt(utils::daughterRow(pi0.dau1Id(), oldPhotonTable));
      auto dau2 = oldPhotonTable.rawIteratorAt(utils::daughterRow(pi0.dau2Id(), oldPhotonTable));

      int64_t dau1Index = photonBuilder.getDaughterIndex(dau1, newPhotonTable, newCollisionTable);
      int64_t dau2Index = photonBuilder.getDaughterIndex(dau2, newPhotonTable, newCollisionTable);

      newPi0Table.producedPi0s(newCollisionTable.producedCollision.lastIndex(),
                                 pi0.pt(),
                                 pi0.eta(),
                                 pi0.phi(),
                                 pi0.mass(),
                                 dau1Index,
                                 dau2Index);
      newPi0Table.producedPi0Masks(pi0.maskDau());
    }
  }

  template <typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7, typename T8, typename T9>
  void processEtas(T1 const& col, T2 const& /*etaTable*/, T3 const& oldPhotonTable, T4& partitionEta, T5& photonBuilder, T6& cache, T7& newEtaTable, T8& newPhotonTable, T9& newCollisionTable)
  {
    if (mLimitEta == 0) { // Etas disabled
      return;
    }

    auto etaSlice = partitionEta->sliceByCached(o2::aod::femtobase::stored::fColId, col.globalIndex(), cache);

    for (auto const& eta : etaSlice) {
      auto dau1 = oldPhotonTable.rawIteratorAt(utils::daughterRow(eta.dau1Id(), oldPhotonTable));
      auto dau2 = oldPhotonTable.rawIteratorAt(utils::daughterRow(eta.dau2Id(), oldPhotonTable));

      int64_t dau1Index = photonBuilder.getDaughterIndex(dau1, newPhotonTable, newCollisionTable);
      int64_t dau2Index = photonBuilder.getDaughterIndex(dau2, newPhotonTable, newCollisionTable);

      newEtaTable.producedEtas(newCollisionTable.producedCollision.lastIndex(),
                               eta.pt(),
                               eta.eta(),
                               eta.phi(),
                               eta.mass(),
                               dau1Index,
                               dau2Index);
      newEtaTable.producedPhiMasks(eta.maskDau());
    }
  }

 private:
  int mLimitPi0 = 0;
  int mLimitEta = 0;

  std::unordered_map<int64_t, int64_t> indexMap; // for mapping neutral tracks to daughters of omegas ...
};

} // namespace o2::analysis::femto::twophotonresonancebuilder
#endif // PWGCF_FEMTO_CORE_TWOPHOTONRESONANCEBUILDER_H_
