#ifndef _ots_ROCCalorimeterInterface_h_
#define _ots_ROCCalorimeterInterface_h_

#include "otsdaq-mu2e/FEInterfaces/ROCPolarFireCoreInterface.h"

#include <array>

#define MZ_ADDRESS     262
#define MZ_BUFFER_SIZE 46

namespace ots
{
class ROCCalorimeterInterface : public ROCPolarFireCoreInterface
{
  public:
	ROCCalorimeterInterface(const std::string& rocUID, const ConfigurationTree& theXDAQContextConfigTree, const std::string& interfaceConfigurationPath);

	~ROCCalorimeterInterface(void);

	// state machine
	//----------------
	void configure(void) override;
	// void halt	(void) override;
	// void pause	(void) override;
	// void resume	(void) override;
	void start(std::string runNumber) override;
	// void stop	(void) override;
	bool running(void) override;

	virtual void writeDelay(uint16_t delay) override;  // 5ns steps
	virtual int  readDelay(void) override;             // 5ns steps
	virtual int  readDTCLinkLossCounter(void) override;
	virtual void resetDTCLinkLossCounter(void) override;

	// write and read to registers
	virtual void     writeEmulatorRegister(uint16_t address, uint16_t data_to_write) override;
	virtual uint16_t readEmulatorRegister(uint16_t address) override;

	virtual void readROCBlock(std::vector<DTCLib::roc_data_t>& data, DTCLib::roc_address_t address, uint16_t wordCount, bool incrementAddress) override;
	virtual void universalBlockRead(char* address, char* returnValue, unsigned int numberOfBytes) override;

	bool emulatorWorkLoop(void) override;

	enum CaloRegisters
	{
		// clang-format off
        ROC_ADDRESS_DDRRESET                 = 14,
        ROC_ADDRESS_ANALOGRESET              = 13,
        ROC_ADDRESS_IS_PATTERN               = 8,

        ROC_ADDRESS_ERRCNT                   = 17,

        ROC_ADDRESS_WORKMODE                 = 122,

        ROC_ADDRESS_EW_LENGHT                = 123,
        ROC_ADDRESS_EW_BLIND                 = 124,
        ROC_ADDRESS_EW_DELAY                 = 125,

        ROC_ADDRESS_MASK_A                   = 120,
        ROC_ADDRESS_MASK_B                   = 121,
        ROC_ADDRESS_BASE_THRESHOLD           = 100,

        ROC_ADDRESS_IS_COUNTER               = 79,
        ROC_ADDRESS_COUNTER_IS_FALLING       = 80,
        ROC_ADDRESS_COUNTER_SIZE             = 81,

        ROC_ADDRESS_IS_LASER                 = 78,
        ROC_ADDRESS_LASER_DELAY              = 77,

        ROC_ADDRESS_MZB_BUSY                 = 140,

        ROC_ADDRESS_SELECTLINE               = 141,

        ROC_ADDRESS_BOARD_ID                 = 142,

        ROC_ADDRESS_OSCMODE_FLAG             = 148,
        ROC_ADDRESS_OSCMODE_LENGHT           = 149,

        ROC_ADDRESS_BOARD_U_ID_LSB           = 145,
        ROC_ADDRESS_BOARD_U_ID_CSB           = 146,
        ROC_ADDRESS_BOARD_U_ID_MSB           = 147,

        ROC_ADDRESS_SIMWF_ENABLE_A           = 150,
        ROC_ADDRESS_SIMWF_ENABLE_B           = 151,
        ROC_ADDRESS_SIMWF_MULTI_A            = 152,
        ROC_ADDRESS_SIMWF_MULTI_B            = 153,

		ROC_ADDRESS_HIT_LENGTH               = 154,

        // laser pulse on the EVM_CALO pin (laser_pulse_ctrl); firmware 1.5 and later
        ROC_ADDRESS_LASER_MASTER             = 155,  // bit 0: 1 = this ROC drives the laser
        ROC_ADDRESS_LASER_SOURCE             = 156,  // bit 0: 0 = heartbeat EVT_MODE[16], 1 = EW tag prescale
        ROC_ADDRESS_LASER_PRESCALE           = 157,  // laser window when EW tag mod N = 0, 0 = never
        // laser pulse length, delay and counter; firmware 1.16 and later
        ROC_ADDRESS_LASER_PULSE_WIDTH        = 172,  // pulse length in 5 ns ticks, 0 counts as 1, above 2000 as 2000 (10 us); reset 400
        ROC_ADDRESS_LASER_PULSE_DELAY        = 173,  // pulse starts DELAY + 1 ticks (5 ns) after the event window marker; reset 0
        ROC_ADDRESS_LASER_PULSE_COUNT        = 174,  // read only: pulses emitted, 16 bit, wraps

        ROC_ADDRESS_CHTYPE_0                 = 160,  // channel type -> DET field of the hits, 2 bits/channel: ch 0-7
        ROC_ADDRESS_CHTYPE_1                 = 161,  //   ch 8-15
        ROC_ADDRESS_CHTYPE_2                 = 162,  //   ch 16-19 (bits 7:0); firmware 1.7 and later

        // hit length per channel type (samples, 10 bits); firmware 1.11 and later. Defaults MIN 0, MAX 100 (as before)
        ROC_ADDRESS_HITLEN_MIN_CAL           = 158,  // CAL (CsI): the hit stays open at least MIN samples
        ROC_ADDRESS_HITLEN_MAX_CAL           = 159,  //   and is closed after MAX samples
        ROC_ADDRESS_HITLEN_MIN_CAPHRI        = 163,
        ROC_ADDRESS_HITLEN_MAX_CAPHRI        = 164,
        ROC_ADDRESS_HITLEN_MIN_PIN           = 165,
        ROC_ADDRESS_HITLEN_MAX_PIN           = 166,
        ROC_ADDRESS_HITLEN_MIN_EMPTY         = 167,
        ROC_ADDRESS_HITLEN_MAX_EMPTY         = 168,

        ROC_ADDRESS_HITRATE_SEQ              = 169,  // hit rate update counter (+1 per second of open event window); firmware 1.9 and later
        ROC_ADDRESS_HITRATE_BLOCKED_A        = 170,  // bit n = ch n (0-9) writing a hit for > 7/8 of the open window (layout of MASK_A)
        ROC_ADDRESS_HITRATE_BLOCKED_B        = 171,  // bit n = ch n+10 (layout of MASK_B)
        ROC_ADDRESS_HITRATE_BASE             = 176,  // 176 + ch (0-19): hits per second of open event window, 0xFFFF = saturated

        ROC_ADDRESS_FW_PROJECT_ID            = 240,
        ROC_ADDRESS_FW_GIT_SHA               = 241,
        ROC_ADDRESS_FW_BUILD_DATE_LO         = 242,
        ROC_ADDRESS_FW_BUILD_DATE_HI         = 243,
        ROC_ADDRESS_FW_BUILD_TIME_LO         = 244,
        ROC_ADDRESS_FW_BUILD_TIME_HI         = 245,
        ROC_ADDRESS_FW_VERSION               = 246,

        ROC_ADDRESS_SW_GIT_SHA               = 247,
        ROC_ADDRESS_SW_HEX_HASH              = 248,
        ROC_ADDRESS_SW_BUILD_DATE_LO         = 249,
        ROC_ADDRESS_SW_BUILD_DATE_HI         = 250
		// clang-format on
	};

	bool     hasBoardIdFromSerial() const { return boardConfig_.identityValid; }
	uint16_t getCachedSerialReg147() const { return boardConfig_.serial; }
	uint16_t getCachedBoardIdFromDB() const { return boardConfig_.boardID; }

	int GetTemperature(int idchannel);
	//	temperature--
	class Thermometer
	{
	  private:
		double mnoiseTemp;

	  public:
		void noiseTemp(double intemp)
		{
			mnoiseTemp = (double)intemp + 0.05 * (intemp * ((double)rand() / (RAND_MAX)) - 0.5);
			return;
		}
		double GetBoardTempC() { return mnoiseTemp; }
	};

	Thermometer temp1_;
	double      inputTemp_;

	void Configure(__ARGS__);
	void ScarsiTest(__ARGS__);
	void SetVoltageChannel(__ARGS__);
	void GetVoltageChannel(__ARGS__);
	void GetTempChannel(__ARGS__);

	// void SetupForPatternDataTaking(__ARGS__); // Moved to ROCPolarFireCoreInterface::ROCPolarFireCoreInterface,
	// otsdaq_mu2e/otsdaq-mu2e/FEInterfaces/ROCPolarFireCoreInterfaceImpl.cc
	void SetupForPatternFixedLengthDataTaking(__ARGS__);
	void SetupForPatternFixedLengthDataTaking(unsigned int numberOfWords);
	void SetupForADCsDataTaking(__ARGS__);
	void SetupForADCsDataTaking(bool setThr, bool isNfw, unsigned int threshold);

	void SendMzCommand(__ARGS__);
	void EvaluateBlockWriteErrorRate(__ARGS__);
	void ROCSlowControl(__ARGS__);

	void TRADSlowControl(__ARGS__);
	void TRADSetMask(__ARGS__);
	void TRADSetMask(unsigned int TRADMask);

	void SendMzCommand(std::string command, float paramVect[]);
	void EnableAndPowerSiPMs(__ARGS__);
	void EnableAndPowerSiPMs(bool hvonoff, float vbias);
	void SetBoardVoltages(__ARGS__);
	void SetBoardVoltages(bool hvonoff);
	void SetBoardVoltages(bool hvonoff, int boardID, std::string conf);
	void SetupForNoiseTaking(__ARGS__);
	void SetupForNoiseTaking(unsigned int numberOfsamples);
	void RMZB_writeAllSiPMbias(float* hv);
	void EnableDisableLEDs(__ARGS__);
	void FindBoardIDFromSerial(__ARGS__);
	void DebugDatabaseLookup(__ARGS__);

	void ConfigureLink(__ARGS__);
	void ConfigureLink(std::string conf, std::string confFile, bool hvonoff, bool doCalibration, bool setThresholds, int offset);
	void CalibrateMZB(__ARGS__);
	void CalibrateMZB();

	void ToggleMBBusy(__ARGS__);
	void ToggleMBBusy(bool busyonoff);
	void SetADCsThresholds(__ARGS__);
	void SetADCsThresholds(int offset);
	void SetChannelTypes();  // sensorType of the 20 channels into the DET field of the hits (registers 160-162)
	void SetupForMuLifetimeRun(__ARGS__);
	void SetLaserTrigger(__ARGS__);                                                                  // registers 155-157
	bool SetHitLengths(const uint16_t minLength[4], const uint16_t maxLength[4], std::ostream& os);  // registers 158-168

	void        ReadVoltagesFromDB(__ARGS__);
	void        ReadChannelStatusFromDB(__ARGS__);
	void        PrintROCConfiguration(__ARGS__);
	std::string getFirmwareVersion(void) override;
	std::string getFirmwareInventoryHeader(void) override;
	std::string getFirmwareInventoryRow(void) override;
	std::string getFirmwareInventoryJSON(void) override;
	void        PrintROCFirmwareVersion(__ARGS__);
	// void ReadVoltagesFromDB();

	void ReadROCErrorCounter(__ARGS__);
	void ReadROCHitRates(__ARGS__);
	void ReadMBRegisters(__ARGS__);
	void GetMZBStatus(__ARGS__);

	void         CreateGlobalROCTable(__ARGS__);
	TableVersion CreateGlobalROCTable(std::ostream& os, bool saveTemporaryTable = true);

	virtual void GetStatus(__ARGS__) override;

  private:
	static constexpr int MAX_BOARD_ID    = 160;  // Maximum valid board ID for calorimeter DIRACs, see also CaloConst::_nDIRAC from Offline/DataProducts/inc/CaloConst.hh
	static constexpr int INVALID_BOARDID = 9999;

	// Laser pulse set at configure, on the laser board only: prescale of the EW tag (source 1)
	static constexpr uint16_t LASER_BOARD_ID   = 160;  // DIRAC that drives the laser (EVM_CALO)
	static constexpr double   LASER_RATE_HZ    = 2.0;
	static constexpr double   EVENT_WINDOW_SEC = 100e-6;                                                                 // CFO event window period (10 kHz)
	static constexpr uint16_t LASER_PRESCALE   = static_cast<uint16_t>(1.0 / (LASER_RATE_HZ * EVENT_WINDOW_SEC) + 0.5);  // 5000
	static_assert(LASER_PRESCALE > 0, "laser prescale must be > 0");

	struct CaloChannelConfig
	{
		float       voltage       = 0.0f;
		int         threshold     = 2300;
		std::string sensorType    = "UNKNOWN";
		std::string channelStatus = "undefined";

		bool isPinDiode() const { return sensorType == "PIN-DIODE"; }
		// Channels not flagged "good" (dead, hot, undefined, ...) are masked: bias 0 and disabled in the ROC mask registers
		bool isMasked() const { return channelStatus != "good"; }
	};

	struct CaloBoardConfig
	{
		bool identityValid        = false;
		bool voltagesLoaded       = false;
		bool thresholdsLoaded     = false;
		bool statusLoaded         = false;
		bool mzbCalibrationLoaded = false;

		uint16_t serial  = 0;
		uint16_t boardID = INVALID_BOARDID;

		std::string voltageRecordUID;
		std::string thresholdRecordUID;
		std::string statusRecordUID;
		std::string mzbCalibrationRecordUID;

		std::array<CaloChannelConfig, 20> channels;

		// ROC MASK_A (ch 0-9) / MASK_B (ch 10-19), bit = 1 means channel enabled
		uint16_t rocMaskA() const { return enabledBits_(0); }
		uint16_t rocMaskB() const { return enabledBits_(10); }

	  private:
		uint16_t enabledBits_(int firstChannel) const
		{
			uint16_t mask = 0;
			for(int i = 0; i < 10; ++i)
				if(!channels[firstChannel + i].isMasked())
					mask |= (1 << i);
			return mask;
		}
	};

	void updateBoardIdFromSerial_();

	bool loadVoltagesFromDB_(std::ostream& os);
	bool loadThresholdsFromDB_(std::ostream& os);
	bool loadStatusFromDB_(std::ostream& os);
	bool isPinDiodeChannel_(int ch) const;

	CaloBoardConfig boardConfig_;

	static const std::set<DTCLib::roc_address_t> SPECIAL_BLOCK_READ_ADDRS_;
};

}  // namespace ots

#endif
