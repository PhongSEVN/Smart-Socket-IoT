import React from 'react';

const StatWidget = ({ icon, title, value, subtitle }) => {
  return (
    <div style={styles.card}>
      <div style={styles.iconContainer}>
        {icon}
      </div>
      <div style={styles.content}>
        <p style={styles.title}>{title}</p>
        <h4 style={styles.value}>{value}</h4>
        {subtitle && <p style={styles.subtitle}>{subtitle}</p>}
      </div>
    </div>
  );
};

const styles = {
  card: {
    backgroundColor: '#fff',
    borderRadius: '20px',
    padding: '20px',
    display: 'flex',
    alignItems: 'center',
    boxShadow: '0px 18px 40px rgba(112, 144, 176, 0.12)',
    minWidth: '200px',
    flex: 1
  },
  iconContainer: {
    width: '56px',
    height: '56px',
    borderRadius: '50%',
    backgroundColor: '#F4F7FE',
    display: 'flex',
    alignItems: 'center',
    justifyContent: 'center',
    marginRight: '15px',
    color: 'var(--color-primary)',
    fontSize: '24px'
  },
  content: {
    display: 'flex',
    flexDirection: 'column'
  },
  title: {
    color: '#A3AED0',
    fontSize: '14px',
    margin: 0,
    marginBottom: '5px'
  },
  value: {
    color: 'var(--color-secondary)',
    fontSize: '24px',
    fontWeight: 700,
    margin: 0
  },
  subtitle: {
    fontSize: '12px',
    color: '#05CD99', 