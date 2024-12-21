// #pragma once

// #include "types.h"
// #include <vector>
// #include <unordered_map>

// using namespace std;

// class Scan {
// public:
// 	Scan(const uint8 numComponents,
// 			 const unordered_map<uint8, uint8>& componentIdToTableId,
// 			 const uint8 spectralStart,
// 			 const uint8 spectralEnd,
// 			 const uint8 successiveApproximation,
// 			 const vector<uint8>& scanData);
// 	~Scan() = default;
	
// 	const uint8 getNumComponents() const;
// 	const unordered_map<uint8, uint8>& getComponentIdToTableId() const;
// 	const uint8 getTableId(const uint8 componentId) const;
// 	const uint8 getSpectralStart() const;
// 	const uint8 getSpectralEnd() const;
// 	const uint8 getSuccessiveApproximation() const;
// 	const vector<uint8>& getScanData() const;

// private:
// 	const uint8 numComponents;
// 	const unordered_map<uint8, uint8> componentIdToTableId;
// 	const uint8 spectralStart;
// 	const uint8 spectralEnd;
// 	const uint8 successiveApproximation;
// 	const vector<uint8> scanData;
// };
