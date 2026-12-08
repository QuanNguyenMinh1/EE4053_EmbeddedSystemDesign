#ifndef INC_STM32F103XX_H_
#define INC_STM32F103XX_H_

#include <stdint.h>

#define __vo	volatile


typedef struct {
	volatile uint32_t CR;		// offset = 0x000
	volatile uint32_t CFGR;		// offset = 0x004
	volatile uint32_t CIR;		// offset = 0x008
	volatile uint32_t APB2RSTR;	// offset = 0x00C
	volatile uint32_t APB1RSTR;	// offset = 0x010
	volatile uint32_t AHBENR;	// offset = 0x014
	volatile uint32_t APB2ENR;	// offset = 0x018
	volatile uint32_t APB1ENR;	// offset = 0x01C
	volatile uint32_t BDCR;		// offset = 0x020
	volatile uint32_t CSR;		// offset = 0x024
	volatile uint32_t AHBSTR;	// offset = 0x028
	volatile uint32_t CFGR2;	// offset = 0x02C

} RCC_RegDef_t;



#define RCC_BASE        0x40021000UL
#define RCC     		((RCC_RegDef_t *) RCC_BASE)



// offset RCC_CR register
#define RCC_HSION_OFFSET		0
#define RCC_HSIRDY_OFFSET		1
#define RCC_HSITRIM_OFFSET		3
#define RCC_HSICAL_OFFSET		8
#define RCC_HSEON_OFFSET		16
#define RCC_HSERDY_OFFSET		17
#define RCC_HSEBYP_OFFSET		18
#define RCC_CSSON_OFFSET		19
#define RCC_PLLON_OFFSET		24
#define RCC_PLLRDY_OFFSET		25
#define RCC_PLL2ON_OFFSET		26
#define RCC_PLL2RDY_OFFSET		27
#define RCC_PLL3RDY_OFFSET		29

// OFFSET for RCC_CFGR register
#define RCC_SW_OFFSET			0
#define RCC_SWS_OFFSET			2
#define RCC_HPRE_OFFSET			4
#define	RCC_PPRE1_OFFSET		8
#define RCC_PPRE2_OFFSET		11
#define RCC_ADCPRE_OFFSET		14
#define RCC_PLLSRC_OFFSET		16
#define RCC_PLLXTPRE_OFFSET		17
#define RCC_PLLMUL_OFFSET		18
#define RCC_OTGFSPRE_OFFSET		22
#define RCC_MCO_OFFSET			24

// offset for RCC_APB2ENR
#define RCC_AFIOEN_OFFSET		0
#define RCC_IOPAEN_OFFSET		2
#define RCC_IOPBEN_OFFSET		3
#define RCC_IOPCEN_OFFSET		4
#define RCC_IOPDEN_OFFSET		5
#define RCC_IOPEEN_OFFSET		6
#define RCC_ADC1EN_OFFSET		9
#define RCC_ADC2EN_OFFSET		10
#define RCC_TIM1EN_OFFSET		11
#define RCC_SPI1EN_OFFSET		12
#define RCC_USART1EN_OFFSET		14

// offset for RCC_APB1ENR
#define RCC_TIM2EN_OFFSET		0
#define RCC_TIM3EN_OFFSET		1
#define RCC_TIM4EN_OFFSET		2
#define RCC_TIM5EN_OFFSET		3
#define RCC_TIM6EN_OFFSET		4
#define RCC_TIM7EN_OFFSET		5
#define RCC_TIM12EN_OFFSET		6
#define RCC_TIM13EN_OFFSET		7
#define RCC_TIM14EN_OFFSET		8
#define RCC_WWDGEN_OFFSET		11
#define RCC_SPI2EN_OFFSET		14
#define RCC_SPI3EN_OFFSET		15
#define RCC_USART2EN_OFFSET		17
#define RCC_USART3EN_OFFSET		18
#define RCC_UART4EN_OFFSET		19
#define RCC_UART5EN_OFFSET		20
#define RCC_I2C1EN_OFFSET		21
#define RCC_I2C2EN_OFFSET		22
#define RCC_USBEN_OFFSET		23
#define RCC_CANEN_OFFSET		25
#define RCC_BKPEN_OFFSET		27
#define RCC_PWREN_OFFSET		28
#define RCC_DACEN_OFFSET		29



typedef struct {
	volatile uint32_t CRL;	// offset = 0x00
	volatile uint32_t CRH;	// offset = 0x04
	volatile uint32_t IDR;	// offset = 0x08
	volatile uint32_t ODR;	// offset = 0x0C
	volatile uint32_t BSRR;	// offset = 0x10
	volatile uint32_t BRR;	// offset = 0x14
	volatile uint32_t LCKR;	// offset = 0x18
} GPIO_RegDef_t;


// BASE
#define GPIOA_BASE		0x40010800UL

// STRUCT for GPIO A
#define GPIOA			((GPIO_RegDef_t *) GPIOA_BASE)


// BASE
#define GPIOB_BASE		0x40010C00UL
// STRUCT for GPIO C
#define GPIOB			((GPIO_RegDef_t *) GPIOB_BASE)


// BASE
#define GPIOC_BASE		0x40011000UL
// STRUCT for GPIO C
#define GPIOC			((GPIO_RegDef_t *) GPIOC_BASE)

#define BLUEPILL_LED_C13_LOGIC_HIGH		0		// ACTIVE LOW (according to the schematic of Bluepill)
#define BLUEPILL_LED_C13_LOGIC_LOW		1		// ACTIVE LOW (according to the schematic of Bluepill)


// OFFSET for GPIO_CRL Register
#define GPIO_MODE0_OFFSET	0
#define GPIO_CNF0_OFFSET	2
#define GPIO_MODE1_OFFSET	4
#define GPIO_CNF1_OFFSET	6
#define GPIO_MODE2_OFFSET	8
#define GPIO_CNF2_OFFSET	10
#define GPIO_MODE3_OFFSET	12
#define GPIO_CNF3_OFFSET	14
#define GPIO_MODE4_OFFSET	16
#define GPIO_CNF4_OFFSET	18
#define GPIO_MODE5_OFFSET	20
#define GPIO_CNF5_OFFSET	22
#define GPIO_MODE6_OFFSET	24
#define GPIO_CNF6_OFFSET	26
#define GPIO_MODE7_OFFSET	28
#define GPIO_CNF7_OFFSET	30

// OFFSET reg CR High
#define GPIO_MODE8_OFFSET	0
#define GPIO_CNF8_OFFSET	2
#define GPIO_MODE9_OFFSET	4
#define GPIO_CNF9_OFFSET	6
#define GPIO_MODE10_OFFSET	8
#define GPIO_CNF10_OFFSET	10
#define GPIO_MODE11_OFFSET	12
#define GPIO_CNF11_OFFSET	14
#define GPIO_MODE12_OFFSET	16
#define GPIO_CNF12_OFFSET	18
#define GPIO_MODE13_OFFSET	20
#define GPIO_CNF13_OFFSET	22
#define GPIO_MODE14_OFFSET	24
#define GPIO_CNF14_OFFSET	26
#define GPIO_MODE15_OFFSET	28
#define GPIO_CNF15_OFFSET	30

// Công thức offset
#define GPIO_CR_MODE_POS(pin)     ((pin % 8) * 4)
#define GPIO_CR_CNF_POS(pin)      (((pin % 8) * 4) + 2)


//	I2C
typedef struct {
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t OAR1;
	volatile uint32_t OAR2;  // Offset: 0x0C  <-- BỔ SUNG THANH GHI NÀY
	volatile uint32_t DR;
	volatile uint32_t SR1;
	volatile uint32_t SR2;
	volatile uint32_t CCR;
	volatile uint32_t TRISE;
} I2C_RegDef_t;


#define I2C1_BASE		0x40005400UL
#define I2C2_BASE		0x40005800UL

#define I2C1			((I2C_RegDef_t *) I2C1_BASE)

// OFFSET for I2C_CR1 Register
#define I2C_PE_OFFSET			0
#define I2C_SM_BUS_OFFSET		1
#define I2C_SMBTYPE_OFFSET		3
#define I2C_ENARP_OFFSET		4
#define I2C_ENPEC_OFFSET		5
#define I2C_ENGC_OFFSET			6
#define I2C_NOSTRETCH_OFFSET	7
#define I2C_START_OFFSET		8
#define I2C_STOP_OFFSET			9
#define I2C_ACK_OFFSET			10
#define I2C_POS_OFFSET			11
#define I2C_CR1_PEC_OFFSET		12
#define I2C_ALERT_OFFSET		13
#define I2C_SWRST_OFFSET		15

// OFFSET for I2C_CR2 Register
#define I2C_FREQ_OFFSET			0
#define I2C_ITERREN_OFFSET		8
#define I2C_ITEVTEN_OFFSET		9
#define I2C_ITBUFEN_OFFSET		10
#define I2C_DMAEN_OFFSET		11
#define I2C_LAST_OFFSET			12

// OFFSET for I2C_OAR1 Register
#define I2C_ADD0_OFFSET			0	// bit 0 if mode = 10-bit, dont care if mode = 7-bit
#define I2C_ADD_OFFSET			1	// 7-bit of address
#define I2C_ADDMODE_OFFSET		15

// OFFSET for I2C_OAR2 Register
#define I2C_ENDUAL_OFFSET		0
#define I2C_ADD2_OFFSET			1

// OFFSET for I2C_DR Register
#define I2C_DR_OFFSET			0

// OFFSET for I2C_SR1 Register
#define I2C_SB_OFFSET			0
#define I2C_ADDR_OFFSET			1
#define I2C_BTF_OFFSET			2
#define I2C_ADD10_OFFSET		3
#define I2C_STOPF_OFFSET		4
#define I2C_RxNE_OFFSET			6
#define I2C_TxE_OFFSET			7
#define I2C_BERR_OFFSET			8
#define I2C_ARLO_OFFSET			9
#define I2C_AF_OFFSET			10
#define I2C_OVR_OFFSET			11
#define I2C_PECERR_OFFSET		12
#define I2C_TIMEOUT_OFFSET		14
#define I2C_SMBALERT_OFFSET		15

// OFFSET for I2C_SR2 Register
#define I2C_MSL_OFFSET			0
#define I2C_BUSY_OFFSET			1
#define I2C_TRA_OFFSET			2
#define I2C_GENCALL_OFFSET		4
#define I2C_SMBDEFAUL_OFFSET	5
#define I2C_SMBHOST_OFFSET		6
#define I2C_DUALF_OFFSET		7
#define I2C_SR2_PEC_OFFSET		8

// OFFSET for I2C_CCR Register
#define I2C_CCR_OFFSET			0
#define I2C_DUTY_OFFSET			14
#define I2C_FS					15

// OFFSET for I2C_TRISE Register
#define I2C_TRISE_OFFSET		0



typedef struct
{
    volatile uint32_t ACR;      // Flash access control register (Offset: 0x00)
    volatile uint32_t KEYR;     // FPEC key register            (Offset: 0x04)
    volatile uint32_t OPTKEYR;  // Flash OPTKEY register        (Offset: 0x08)
    volatile uint32_t SR;       // Flash status register        (Offset: 0x0C)
    volatile uint32_t CR;       // Flash control register       (Offset: 0x10)
    volatile uint32_t AR;       // Flash address register       (Offset: 0x14)
    volatile uint32_t RESERVED; // Reserved                     (Offset: 0x18)
    volatile uint32_t OBR;      // Option byte register         (Offset: 0x1C)
    volatile uint32_t WRPR;     // Write protection register    (Offset: 0x20)
} FLASH_RegDef_t;

#define FLASH_BASE				0x40022000UL
#define FLASH                   ((FLASH_RegDef_t *) FLASH_BASE)

// offset FLASH_ACR register
#define FLASH_LATENCY_OFFSET	0
#define FLASH_HLFCYA_OFFSET		3
#define FLASH_PRFTBE_OFFSET		4
#define FLASH_PRFTBS_OFFSET		5



/*	Timer (inside Core Cortex-M3)	*/

typedef struct {
	volatile uint32_t STK_CTRL;	//	offset: 0x00
	volatile uint32_t STK_LOAD;	//	offset: 0x04
	volatile uint32_t STK_VAL;	//	offset: 0x08
	volatile uint32_t STK_CALIB;	//	offset: 0x0C
} SYSTICK_RegDef_t;


#define SYSTICK_BASE	0xE000E010
#define SYSTICK			((SYSTICK_RegDef_t *) SYSTICK_BASE)


// OFFSET for STK_CTRL
#define SYSTICK_ENABLE_OFFSET		0
#define SYSTICK_TICKINT_OFFSET		1
#define SYSTICK_CLKSOURCE_OFFSET	2
#define SYSTICK_COUNTFLAG_OFFSET	16

// OFFSET for STK_LOAD
#define SYSTICK_RELOAD_OFFSET		0

// OFFSET for STK_VAL
#define SYSTICK_CURRENT_OFFSET		0

// OFFSET for STK_CALIB
#define SYSTICK_TENMS_OFFSET		0
#define SYSTICK_SKEW_OFFSET			30
#define SYSTICK_NOREF_OFFSET		31

/*	Timer Peripherals	*/
typedef struct
{
    volatile uint32_t CR1;        /* TIM control register 1,                   Address offset: 0x00 */
    volatile uint32_t CR2;        /* TIM control register 2,                   Address offset: 0x04 */
    volatile uint32_t SMCR;       /* TIM slave mode control register,          Address offset: 0x08 */
    volatile uint32_t DIER;       /* TIM DMA/interrupt enable register,        Address offset: 0x0C */
    volatile uint32_t SR;         /* TIM status register,                      Address offset: 0x10 */
    volatile uint32_t EGR;        /* TIM event generation register,            Address offset: 0x14 */
    volatile uint32_t CCMR1;      /* TIM capture/compare mode register 1,      Address offset: 0x18 */
    volatile uint32_t CCMR2;      /* TIM capture/compare mode register 2,      Address offset: 0x1C */
    volatile uint32_t CCER;       /* TIM capture/compare enable register,      Address offset: 0x20 */
    volatile uint32_t CNT;        /* TIM counter register,                     Address offset: 0x24 */
    volatile uint32_t PSC;        /* TIM prescaler,                            Address offset: 0x28 */
    volatile uint32_t ARR;        /* TIM auto-reload register,                 Address offset: 0x2C */
    volatile uint32_t RCR;        /* TIM repetition counter register (TIM1),   Address offset: 0x30 */
    volatile uint32_t CCR1;       /* TIM capture/compare register 1,           Address offset: 0x34 */
    volatile uint32_t CCR2;       /* TIM capture/compare register 2,           Address offset: 0x38 */
    volatile uint32_t CCR3;       /* TIM capture/compare register 3,           Address offset: 0x3C */
    volatile uint32_t CCR4;       /* TIM capture/compare register 4,           Address offset: 0x40 */
    volatile uint32_t BDTR;       /* TIM break and dead-time register (TIM1), Address offset: 0x44 */
    volatile uint32_t DCR;        /* TIM DMA control register,                 Address offset: 0x48 */
    volatile uint32_t DMAR;       /* TIM DMA address for full transfer,        Address offset: 0x4C */
} TIM_RegDef_t;




#define TIM1_BASE	0x40012C00UL
#define TIM2_BASE	0x40000000UL
#define TIM3_BASE	0x40000400UL
#define TIM4_BASE	0x40000800UL

#define TIM1		((TIM_RegDef_t*) TIM1_BASE)
#define TIM2		((TIM_RegDef_t*) TIM2_BASE)
#define TIM3		((TIM_RegDef_t*) TIM3_BASE)
#define TIM4		((TIM_RegDef_t*) TIM4_BASE)

/* TIMx -> CR1 */
#define TIM_CR1_CEN_OFFSET           0U
#define TIM_CR1_UDIS_OFFSET          1U
#define TIM_CR1_URS_OFFSET           2U
#define TIM_CR1_OPM_OFFSET           3U
#define TIM_CR1_DIR_OFFSET           4U
#define TIM_CR1_CMS_OFFSET           5U
#define TIM_CR1_ARPE_OFFSET          7U


/* TIMx -> SMCR (Slave Mode Control - Dùng cho Encoder) */
#define TIM_SMCR_SMS_OFFSET          0U
#define TIM_SMCR_ECE_OFFSET          14U

//#define TIM_SMCR_SMS_ENCODER3        (0x3U << TIM_SMCR_SMS_OFFSET) // Encoder mode 3

/* TIMx -> CCMR1 (Capture/Compare Mode Register 1) */
#define TIM_CCMR1_CC1S_OFFSET        0U
#define TIM_CCMR1_OC1FE_OFFSET       2U
#define TIM_CCMR1_OC1PE_OFFSET       3U
#define TIM_CCMR1_OC1M_OFFSET        4U

#define TIM_CCMR1_CC2S_OFFSET        8U
#define TIM_CCMR1_OC2FE_OFFSET       10U
#define TIM_CCMR1_OC2PE_OFFSET       11U
#define TIM_CCMR1_OC2M_OFFSET        12U

/* TIMx -> CCMR2 (Capture/Compare Mode Register 2) */
#define TIM_CCMR2_CC3S_OFFSET        	0U
#define TIM_CCMR2_CC4S_OFFSET        	8U

//	For Input mode
#define TIM_CCMR2_IC3PSC_OFFSET      	2U
#define TIM_CCMR2_IC3F_OFFSET			4U
#define TIM_CCMR2_IC4PSC_OFFSET			10U
#define TIM_CCMR2_IC4F_OFFSET			12U

//	For Output mode
#define TIM_CCMR2_OC3FE_OFFSET			2U
#define TIM_CCMR2_OC3PE_OFFSET			3U
#define TIM_CCMR2_OC3M_OFFSET			4U
#define TIM_CCMR2_OC3CE_OFFSET			7U
#define TIM_CCMR2_OC4FE_OFFSET			10U
#define TIM_CCMR2_OC4PE_OFFSET			11U
#define TIM_CCMR2_OC4M_OFFSET			12U
#define TIM_CCMR2_OC4CE_OFFSET			15U

/* TIMx -> CCER (Capture/Compare Enable Register) */
#define TIM_CCER_CC1E_OFFSET         0U
#define TIM_CCER_CC1P_OFFSET         1U
#define TIM_CCER_CC2E_OFFSET         4U
#define TIM_CCER_CC2P_OFFSET         5U
#define TIM_CCER_CC3E_OFFSET         8U
#define TIM_CCER_CC3P_OFFSET         9U
#define TIM_CCER_CC4E_OFFSET         12U
#define TIM_CCER_CC4P_OFFSET         13U

/* TIMx -> DIER (DMA/Interrupt Enable) */
#define TIM_DIER_UIE_OFFSET          0U

/* TIMx -> BDTR */
#define TIM_BDTR_DTG_OFFSET         0U
#define TIM_BDTR_LOCK_OFFSET        8U
#define TIM_BDTR_OSSI_OFFSET        10U
#define TIM_BDTR_OSSR_OFFSET        11U
#define TIM_BDTR_BKE_OFFSET         12U
#define TIM_BDTR_BKP_OFFSET         13U
#define TIM_BDTR_AOE_OFFSET         14U
#define TIM_BDTR_MOE_OFFSET         15U

/* TIMx -> EGR */
#define TIM_EGR_UG_OFFSET			0U
#define TIM_EGR_CC1G_OFFSET			1U
#define TIM_EGR_CC2G_OFFSET			2U
#define TIM_EGR_CC3G_OFFSET        	3U
#define TIM_EGR_CC4G_OFFSET			4U
#define TIM_EGR_COMG_OFFSET			5U
#define TIM_EGR_TG_OFFSET			6U
#define TIM_EGR_BG_OFFSET			7U


/*	Universal Synchronus/Asynchronus Receiver Transmitter (USART)	*/

typedef struct {
	volatile uint32_t SR;
	volatile uint32_t DR;
	volatile uint32_t BRR;
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t CR3;
	volatile uint32_t GTPR;
} USART_RegDef_t;



#define USART1_BASE		0x40013800UL
#define USART2_BASE		0x40004400UL
#define USART3_BASE		0x40004800UL
#define UART4_BASE		0x40004C00UL
#define UART5_BASE		0x40005000UL

#define USART1			((USART_RegDef_t*) USART1_BASE)
#define USART2			((USART_RegDef_t*) USART2_BASE)
#define USART3			((USART_RegDef_t*) USART3_BASE)
#define UART4			((USART_RegDef_t*) UART4_BASE)
#define UART5			((USART_RegDef_t*) UART5_BASE)



/* USART -> SR */
#define USART_SR_PE_OFFSET           0U
#define USART_SR_FE_OFFSET           1U
#define USART_SR_NE_OFFSET           2U
#define USART_SR_ORE_OFFSET          3U
#define USART_SR_IDLE_OFFSET         4U
#define USART_SR_RXNE_OFFSET         5U
#define USART_SR_TC_OFFSET           6U
#define USART_SR_TXE_OFFSET          7U

/* USART -> CR1 */
#define USART_CR1_SBK_OFFSET         0U
#define USART_CR1_RWU_OFFSET         1U
#define USART_CR1_RE_OFFSET          2U
#define USART_CR1_TE_OFFSET          3U
#define USART_CR1_IDLEIE_OFFSET      4U
#define USART_CR1_RXNEIE_OFFSET      5U
#define USART_CR1_TCIE_OFFSET        6U
#define USART_CR1_TXEIE_OFFSET       7U
#define USART_CR1_PEIE_OFFSET        8U
#define USART_CR1_PS_OFFSET          9U
#define USART_CR1_PCE_OFFSET         10U
#define USART_CR1_M_OFFSET           12U
#define USART_CR1_UE_OFFSET          13U

/* USART -> CR3 */
#define USART_CR3_EERR_OFFSET        0U
#define USART_CR3_IREN_OFFSET        1U
#define USART_CR3_IRLP_OFFSET        2U
#define USART_CR3_HDSEL_OFFSET       3U
#define USART_CR3_DMAR_OFFSET        6U
#define USART_CR3_DMAT_OFFSET        7U

/* USART -> BRR */
#define USART_BRR_DIV_FRACTION_OFFSET	0U
#define USART_BRR_DIV_MANTISSA_OFFSET	4U



/*		DMA		*/

typedef struct {
    volatile uint32_t ISR;      // DMA interrupt status register (0x00)
    volatile uint32_t IFCR;     // DMA interrupt flag clear register (0x04)
} DMA_RegDef_t;

typedef struct {
    volatile uint32_t CCR;      // DMA channel configuration register (0x00)
    volatile uint32_t CNDTR;    // DMA channel number of data register (0x04)
    volatile uint32_t CPAR;     // DMA channel peripheral address register (0x08)
    volatile uint32_t CMAR;     // DMA channel memory address register (0x0C)
} DMA_Channel_RegDef_t;

/* Address Bases (AHB Bus) */
#define AHBPERIPH_BASE          0x40018000UL
#define DMA1_BASE               0x40020000UL

/* DMA1 Global Controller Macro */
#define DMA1                    ((DMA_RegDef_t*) DMA1_BASE)

/* DMA1 Channel Macros	*/
#define DMA1_Channel1           ((DMA_Channel_RegDef_t*)(DMA1_BASE + 0x0008UL))
#define DMA1_Channel2           ((DMA_Channel_RegDef_t*)(DMA1_BASE + 0x001CUL))
#define DMA1_Channel3           ((DMA_Channel_RegDef_t*)(DMA1_BASE + 0x0030UL))
#define DMA1_Channel4           ((DMA_Channel_RegDef_t*)(DMA1_BASE + 0x0044UL))
#define DMA1_Channel5           ((DMA_Channel_RegDef_t*)(DMA1_BASE + 0x0058UL))
#define DMA1_Channel6           ((DMA_Channel_RegDef_t*)(DMA1_BASE + 0x006CUL))
#define DMA1_Channel7           ((DMA_Channel_RegDef_t*)(DMA1_BASE + 0x0080UL))



/* RCC AHBENR Offset */
#define RCC_DMA1EN_OFFSET       0U

/* DMA_CCRx Offset */
#define DMA_CCR_EN_OFFSET       0U      // Channel enable
#define DMA_CCR_TCIE_OFFSET     1U      // Transfer complete interrupt enable
#define DMA_CCR_HTIE_OFFSET     2U      // Half transfer interrupt enable
#define DMA_CCR_TEIE_OFFSET     3U      // Transfer error interrupt enable
#define DMA_CCR_DIR_OFFSET      4U      // Data transfer direction (0: P2M, 1: M2P)
#define DMA_CCR_CIRC_OFFSET     5U      // Circular mode
#define DMA_CCR_PINC_OFFSET     6U      // Peripheral increment mode
#define DMA_CCR_MINC_OFFSET     7U      // Memory increment mode
#define DMA_CCR_PSIZE_OFFSET    8U      // Peripheral size (00: 8-bit, 01: 16-bit, 10: 32-bit)
#define DMA_CCR_MSIZE_OFFSET    10U     // Memory size
#define DMA_CCR_PL_OFFSET       12U     // Priority level (00: Low, 01: Medium, 10: High, 11: Very High)
#define DMA_CCR_MEM2MEM_OFFSET  14U     // Memory-to-memory mode

/*	DMA_IFCR Offset	*/
#define DMA_IFCR_CGIF1_OFFSET	0U
#define DMA_IFCR_CTCIF1_OFFSET	1U
#define DMA_IFCR_CHTIF1_OFFSET	2U
#define DMA_IFCR_CTEIF1_OFFSET	3U

#define DMA_IFCR_CGIF2_OFFSET	4U
#define DMA_IFCR_CTCIF2_OFFSET	5U
#define DMA_IFCR_CHTIF2_OFFSET	6U
#define DMA_IFCR_CTEIF2_OFFSET	7U

#define DMA_IFCR_CGIF3_OFFSET	8U
#define DMA_IFCR_CTCIF3_OFFSET	9U
#define DMA_IFCR_CHTIF3_OFFSET	10U
#define DMA_IFCR_CTEIF3_OFFSET	11U

#define DMA_IFCR_CGIF4_OFFSET	12U
#define DMA_IFCR_CTCIF4_OFFSET	13U
#define DMA_IFCR_CHTIF4_OFFSET	14U
#define DMA_IFCR_CTEIF4_OFFSET	15U

#define DMA_IFCR_CGIF5_OFFSET	16U
#define DMA_IFCR_CTCIF5_OFFSET	17U
#define DMA_IFCR_CHTIF5_OFFSET	18U
#define DMA_IFCR_CTEIF5_OFFSET	19U

#define DMA_IFCR_CGIF6_OFFSET	20U
#define DMA_IFCR_CTCIF6_OFFSET	21U
#define DMA_IFCR_CHTIF6_OFFSET	22U
#define DMA_IFCR_CTEIF6_OFFSET	23U

#define DMA_IFCR_CGIF7_OFFSET	24U
#define DMA_IFCR_CTCIF7_OFFSET	25U
#define DMA_IFCR_CHTIF7_OFFSET	26U
#define DMA_IFCR_CTEIF7_OFFSET	27U


/*	Independent Watchdog	*/

typedef struct {
	volatile uint32_t KR;	//	offset: 0x00
	volatile uint32_t PR;	//	offset: 0x04
	volatile uint32_t RLR;	//	offset: 0x08
	volatile uint32_t SR;	//	offset: 0x0C
} IWDG_RegDef_t;



#define IWDG_BASE        0x40003000UL
#define IWDG     		((IWDG_RegDef_t *) IWDG_BASE)

//	OFFSETS for IWDG->KR
#define IWDG_KR_KEY_OFFSET	0U

//	OFFSETS for IWDG->PR
#define IWDG_PR_PR_OFFSET	0U

//	OFFSETS for IWDG->RLR
#define IWDG_RLR_RL_OFFSET	0U

//	OFFSETS for IWDG->SR
#define IWDG_SR_PVU_OFFSET	0U
#define IWDG_SR_RVU_OFFSET	1U


/*	Alternative Function I/O	*/


typedef struct
{
    volatile uint32_t EVCR;      // Offset: 0x00
    volatile uint32_t MAPR;      // Offset: 0x04 (Remap register)
    volatile uint32_t EXTICR[4]; // Offset: 0x08 - 0x14
    volatile uint32_t RESERVED0; // Offset: 0x18
    volatile uint32_t MAPR2;     // Offset: 0x1C
} AFIO_RegDef_t;

#define AFIO_BASEADDR       (0x40010000UL)
#define AFIO                ((AFIO_RegDef_t *) AFIO_BASEADDR)

//	OFFSETS for AFIO->MAPR
#define AFIO_MAPR_SPI1_REMAP_OFFSET			0U
#define AFIO_MAPR_I2C1_REMAP_OFFSET			1U
#define AFIO_MAPR_USART1_REMAP_OFFSET		2U
#define AFIO_MAPR_USART2_REMAP_OFFSET		3U
#define AFIO_MAPR_USART3_REMAP_OFFSET		4U
#define AFIO_MAPR_TIM1_REMAP_OFFSET			6U
#define AFIO_MAPR_TIM2_REMAP_OFFSET			8U
#define AFIO_MAPR_TIM3_REMAP_OFFSET			10U
#define AFIO_MAPR_TIM4_REMAP_OFFSET			12U
#define AFIO_MAPR_CAN1_REMAP_OFFSET			13U
#define AFIO_MAPR_PD01_REMAP_OFFSET			15U
#define AFIO_MAPR_TIM5CH4_IREMAP_OFFSET		16U
#define AFIO_MAPR_ADC1_ETRGINJ_REMAP_OFFSET	17U
#define AFIO_MAPR_ADC1_ETRGREG_REMAP_OFFSET	18U
#define AFIO_MAPR_ADC2_ETRGINJ_REMAP_OFFSET	19U
#define AFIO_MAPR_ADC2_ETRGREG_REMAP_OFFSET	20U
#define AFIO_MAPR_ETH_REMAP_OFFSET			21U
#define AFIO_MAPR_CAN2_REMAP_OFFSET			22U
#define AFIO_MAPR_MII_RMII_SEL_OFFSET		23U
#define AFIO_MAPR_SWJ_CFG_OFFSET			24U
#define AFIO_MAPR_SPI3_REMAP_OFFSET			28U
#define AFIO_MAPR_TIM2ITR1_IREMAP_OFFSET	29U
#define AFIO_MAPR_PTP_PPS_REMAP_OFFSET		30U


/* Mã vị trí Ngắt USART3 trên STM32F103 */
#define USART3_IRQn    39

/* Định nghĩa cấu trúc thanh ghi NVIC */
typedef struct
{
    volatile uint32_t ISER[8];                 /* Interrupt Set Enable Registers (0xE000E100) */
    volatile uint32_t RESERVED0[24];
    volatile uint32_t ICER[8];                 /* Interrupt Clear Enable Registers */
    volatile uint32_t RSERVED1[24];
    volatile uint32_t ISPR[8];                 /* Interrupt Set Pending Registers */
    volatile uint32_t RESERVED2[24];
    volatile uint32_t ICPR[8];                 /* Interrupt Clear Pending Registers */
    volatile uint32_t RESERVED3[24];
    volatile uint32_t IABR[8];                 /* Interrupt Active bit Registers */
    volatile uint32_t RESERVED4[56];
    volatile uint8_t  IP[240];                 /* Interrupt Priority Registers (0xE000E400) */
} NVIC_RegDef_t;

#define NVIC_BASEADDR       (0xE000E100UL)
#define NVIC                ((NVIC_RegDef_t *) NVIC_BASEADDR)


#endif
