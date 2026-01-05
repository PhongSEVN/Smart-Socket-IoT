import React, { useState } from 'react';

const DeviceControl = ({ name, type, isOn, icon: Icon }) => {
  const [active, setActive] = useState(isOn);

  const toggle = () => setActive(!active);

  return (
    <div style={styles.card}>
      <div style={styles.iconWrapper(active)}>
        <Icon style={{ color: active ? '#fff' : 'var(--color-primary)', fontSize: '24px' }} />
      </div>
      
      <div style={styles.info}>
        <span style={styles.status}>{active ? 'ON' : 'OFF'}</span>
        <h4 style={styles.name}>{name}</h4>
      </div>

      <div onClick={toggle} style={styles.toggle(active)}>
        <div style={styles.toggleCircle(active)} />
      </div>
    </div>
  );
};

const styles = {
  card: {
    backgroundColor: '#fff',
    borderRadius: '20px',
    padding: '20px',
    boxShadow: '0px 18px 40px rgba(112, 144, 176, 0.12)',
    display: 'flex',
    flexDirection: 'column',
    justifyContent: 'space-between',
    height: '160px',
    position: 'relative'
  },
  iconWrapper: (active) => ({
    width: '48px',
    height: '48px',
    borderRadius: '50%',
    backgroundColor: active ? 'var(--color-primary)' : '#F4F7FE',
    display: 'flex',
    alignItems: 'center',
    justifyContent: 'center',
    transition: 'all 0.3s ease'
  }),
  info: {
    marginTop: '10px'
  },
  status: {
    fontSize: '12px',
    color: '#A3AED0',
    fontWeight: 500
  },
  name: {
    fontSize: '18px',
    fontWeight: 700,
    color: 'var(--color-secondary)',
    margin: '5px 0 0 0'
  },
  toggle: (active) => ({
    width: '40px',
    height: '20px',
    backgroundColor: active ? 'var(--color-primary)' : '#E0E5F2',
    borderRadius: '20px',
    position: 'absolute',
    top: '20px',
    right: '20px',
    cursor: 'pointer',
    transition: 'all 0.3s ease',
    padding: '2px'
  }),
  toggleCircle: (active) => ({
    width: '16px',
    height: '16px',
    backgroundColor: '#fff',
    borderRadius: '50%',
    transform: active ? 'translateX(20px)' : 'translateX(0)',
    transition: 'all 0.3s ease'
  })
};

export default DeviceControl;
