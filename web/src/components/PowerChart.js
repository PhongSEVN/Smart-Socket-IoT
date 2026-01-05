import React from 'react';
import {
  AreaChart,
  Area,
  XAxis,
  YAxis,
  CartesianGrid,
  Tooltip,
  ResponsiveContainer
} from 'recharts';

const data = [
  { name: 'Sep', uv: 4000, pv: 2400, amt: 2400 },
  { name: 'Oct', uv: 3000, pv: 1398, amt: 2210 },
  { name: 'Nov', uv: 2000, pv: 9800, amt: 2290 },
  { name: 'Dec', uv: 2780, pv: 3908, amt: 2000 },
  { name: 'Jan', uv: 1890, pv: 4800, amt: 2181 },
  { name: 'Feb', uv: 2390, pv: 3800, amt: 2500 },
  { name: 'Mar', uv: 3490, pv: 4300, amt: 2100 },
];

const PowerChart = () => {
  return (
    <div style={styles.card}>
      <div style={styles.header}>
        <div>
          <h2 style={styles.value}>$37.5K</h2>
          <p style={styles.label}>Total Traffic</p>
        </div>
        <div style={styles.legend}>
           <span style={styles.indicator}></span> Phone
        </div>
      </div>
      
      <div style={{ height: '250px', width: '100%' }}>
        <ResponsiveContainer width="100%" height="100%">
          <AreaChart
            data={data}
            margin={{
              top: 10,
              right: 30,
              left: 0,
              bottom: 0,
            }}
          >
            <defs>
              <linearGradient id="colorUv" x1="0" y1="0" x2="0" y2="1">
                <stop offset="5%" stopColor="#4318FF" stopOpacity={0.8}/>
                <stop offset="95%" stopColor="#4318FF" stopOpacity={0}/>
              </linearGradient>
            </defs>
            <CartesianGrid strokeDasharray="3 3" vertical={false} stroke="#E0E5F2" />
            <XAxis 
                dataKey="name" 
                axisLine={false} 
                tickLine={false} 
                tick={{fill: '#A3AED0', fontSize: 12}} 
            />
            <YAxis 
                axisLine={false} 
                tickLine={false} 
                tick={{fill: '#A3AED0', fontSize: 12}} 
            />
            <Tooltip />
            <Area 
                type="monotone" 
                dataKey="uv" 
                stroke="#4318FF" 
                fillOpacity={1} 
                fill="url(#colorUv)" 
                strokeWidth={3}
            />
          </AreaChart>
        </ResponsiveContainer>
      </div>
    </div>
  );
};

const styles = {
  card: {
    backgroundColor: '#fff',
    borderRadius: '20px',
    padding: '24px',
    boxShadow: '0px 18px 40px rgba(112, 144, 176, 0.12)',
    height: '100%',
    display: 'flex',
    flexDirection: 'column',
    justifyContent: 'space-between'
  },
  header: {
    display: 'flex',
    justifyContent: 'space-between',
    alignItems: 'flex-start',
    marginBottom: '20px'
  },
  value: {
    fontSize: '34px',
    fontWeight: 700,
    color: 'var(--color-secondary)',
    margin: 0
  },
  label: {
    fontSize: '14px',
    color: '#A3AED0',
    margin: 0
  },
  legend: {
      display: 'flex',
      alignItems: 'center',
      fontSize: '14px',
      color: '#05CD99',
      fontWeight: 700
  },
  indicator: {
      width: '0',
      height: '0',
      borderLeft: '5px solid transparent',
      borderRight: '5px solid transparent',
      borderBottom: '5px solid #05CD99',
      marginRight: '5px'
  }
};

export default PowerChart;
