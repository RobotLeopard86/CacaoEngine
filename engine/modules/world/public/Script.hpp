#pragma once

#include "Cacao/World/Actor.hpp"
#include "DllHelper.hpp"

namespace Cacao {
	/**
	 * @brief A component that
	 */
	class CACAO_API ASTRA_REFLECT Script : public Component {
	  public:
		/**
		 * @brief Runs each dynamic tick that the script is enabled and in an active World
		 *
		 * @warning This callback is called in a @b non-deterministic order; do not expect any form of consistent sequencing between scripts
		 *
		 * @param timestep The time in seconds since the last dynamic tick (not necessarily when the script was executed)
		 */
		virtual void OnDynTick([[maybe_unused]] float timestep) {};

		ASTRASETUP(Script)
		virtual ~Script();

#ifdef _ASTRAGENERATE
		Script() {}
#endif
	  protected:
#ifndef _ASTRAGENERATE
		Script() {}
		friend struct astra::CommonActions<Script>;
		friend struct ScriptVTableIncluder;
#endif

		///@cond
		void OnEnable() override final;
		void OnDisable() override final;
		///@endcond

		/**
		 * @brief Called when the script is enabled
		 */
		virtual void OnEnabled() {}

		/**
		 * @brief Called when the script is disabled
		 */
		virtual void OnDisabled() {}
	};
}