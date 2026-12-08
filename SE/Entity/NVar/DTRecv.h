#pragma once

typedef enum {
	DPT_Int = 0,
	DPT_Float,
	DPT_Vector,
	DPT_VectorXY,
	DPT_String,
	DPT_Array,
	DPT_DataTable,
	DPT_NUMSendPropTypes
} SendPropType;

class RecvTable;

class RecvProp {
	public:
		const char* m_pVarName;
		SendPropType m_RecvType;
		int	m_Flags;
		int	m_StringBufferSize;

		bool m_bInsideArray;

		const void* m_pExtraData;

		RecvProp* m_pArrayProp;
		void* m_ArrayLengthProxy;

		void* m_ProxyFn;
		void* m_DataTableProxyFn;

		RecvTable* m_pDataTable;
		int	m_Offset;

		int	m_ElementStride;
		int	m_nElements;

		const char* m_pParentArrayPropName;
};

class RecvTable {
	public:
		RecvProp* m_pProps;
		int				m_nProps;
		void* m_pDecoder;

		const char* m_pNetTableName;
};
