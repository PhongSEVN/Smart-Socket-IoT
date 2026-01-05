import React from 'react';

const Step2Location = ({ address, setAddress }) => {
    return (
        <div style={styles.stepContainer}>
            <div style={{textAlign: 'center', marginBottom: '30px', marginTop: '30px'}}>
                <h2 style={{color: '#2B3674'}}>Where is your space located?</h2>
                <p style={{color: '#A3AED0'}}>This helps us suggest local settings.</p>
            </div>
            <div style={{width: '100%', maxWidth: '500px'}}>
            <div style={styles.label}>Street Address</div>
            <input 
                style={styles.input} 
                value={address}
                onChange={(e) => setAddress(e.target.value)}
                placeholder="e.g. 11-5 Raddington Rd"
            />
            <div style={styles.label}>City / Country</div>
                <input 
                style={styles.input} 
                defaultValue="London, UK"
                placeholder="City, Country"
            />
            </div>
        </div>
    );
};

const styles = {
    stepContainer: {
        display: 'flex',
        flexDirection: 'column',
        alignItems: 'center',
        width: '100%',
        maxWidth: '600px',
        textAlign: 'center',
        marginTop: '0px'
    },
    label: {
        fontSize: '16px',
        fontWeight: '700',
        color: '#2B3674',
        marginBottom: '10px',
        textAlign: 'left',
        width: '100%'
    },
    input: {
        width: '100%',
        padding: '15px 20px',
        borderRadius: '16px',
        border: '1px solid #F4F7FE',
        fontSize: '16px',
        color: '#2B3674',
        backgroundColor: '#fff',
        boxShadow: '0 5px 15px rgba(0,0,0,0.02)',
        marginBottom: '20px',
        outline: 'none'
    }
};

export default Step2Location;
