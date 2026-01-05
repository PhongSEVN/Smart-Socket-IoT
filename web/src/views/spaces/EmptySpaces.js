import React from 'react';
import { motion } from 'framer-motion';
import noSpaceImg from '../../assets/img/no-space.png';

const EmptySpaces = ({ onStartSetup }) => {
    return (
        <motion.div 
            initial={{ opacity: 0, scale: 0.95 }}
            animate={{ opacity: 1, scale: 1 }}
            transition={{ duration: 0.5 }}
            style={styles.emptyState}
        >
            <h2 style={{ fontSize: '24px', fontWeight: '700', color: '#2B3674', marginBottom: '10px' }}>
                Looks like you have no spaces set up.
            </h2>
            <p style={{ fontSize: '16px', color: '#A3AED0', marginBottom: '40px' }}>
                Add your house and start your smart life!
            </p>
            
            <div style={{ marginBottom: '50px', width: '100%', display: 'flex', justifyContent: 'center' }}>
                <img src={noSpaceImg} alt="No Spaces" style={{ maxWidth: '400px', width: '100%', height: 'auto', objectFit: 'contain' }} />
            </div>

            <button style={{
                backgroundColor: '#2B6FF4',
                color: '#fff',
                border: 'none',
                borderRadius: '12px',
                padding: '15px 40px',
                fontSize: '16px',
                fontWeight: '500',
                cursor: 'pointer',
                boxShadow: '0 4px 10px rgba(43, 111, 244, 0.2)',
                transition: 'all 0.2s ease',
            }} onClick={onStartSetup}>
                Set up your space
            </button>
        </motion.div>
    );
};

const styles = {
    emptyState: {
        display: 'flex',
        flexDirection: 'column',
        alignItems: 'center',
        justifyContent: 'center',
        textAlign: 'center',
        width: '100%',
        height: '100%',
        padding: '40px'
    }
};

export default EmptySpaces;
