#pragma once

#include <cstdint>

#include "Vector.h"
#include "Interfaces/IMovement.h"

class CUserCmd;
class Prediction {
	public:
		Prediction();
		~Prediction() = default;

		float GetServerTime(CUserCmd* cmd = nullptr) const;

		void Predict(CUserCmd* cmd);
		void Stop();

	private:
		CMoveData m_MoveData;

		float m_flOldCurTime;
		float m_flOldFrameTime;

		int* m_iPredictionRandomSeed;
};

inline Prediction EnginePrediction;
