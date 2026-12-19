module.exports = [
  {
    type: 'heading',
    defaultValue: 'no name'
  },
  {
    type: 'section',
    items: [
      {
        type: 'heading',
        defaultValue: 'Product'
      },
      {
        type: 'select',
        messageKey: 'Product',
        label: 'Product name',
        defaultValue: '0',
        options: [
          { label: 'Smartwatch / Montre intelligente', value: '0' },
          { label: 'Pebble / Galet', value: '1' },
          { label: 'Custom', value: '2' }
        ]
      },
      {
        type: 'input',
        messageKey: 'CustomName',
        label: 'Custom name',
        defaultValue: '',
        attributes: { placeholder: 'Peanut Butter', maxlength: 60 }
      },
      {
        type: 'input',
        messageKey: 'CustomNameFr',
        label: 'Custom name in French',
        description: 'Optional. Used with Custom.',
        defaultValue: '',
        attributes: { placeholder: 'Beurre d\u2019arachide', maxlength: 60 }
      },
      {
        type: 'toggle',
        messageKey: 'SongOverride',
        label: 'Song playing replaces the name',
        description: 'While music plays on your phone, its title and artist take the product name\u2019s place. Android only for now.',
        defaultValue: false
      },
      {
        type: 'toggle',
        messageKey: 'HideFrench',
        label: 'Hide French',
        defaultValue: false
      }
    ]
  },
  {
    type: 'section',
    items: [
      {
        type: 'heading',
        defaultValue: 'Packaging'
      },
      {
        type: 'toggle',
        messageKey: 'SimpleCheck',
        label: 'Simple Check logo',
        defaultValue: true
      },
      {
        type: 'toggle',
        messageKey: 'Starburst',
        label: 'Starburst',
        description: 'A white halftone glow behind the product name.',
        defaultValue: false
      },
      {
        type: 'toggle',
        messageKey: 'DateAboveTime',
        label: 'Date above the time',
        description: 'Instead of at the top.',
        defaultValue: false
      }
    ]
  },
  {
    type: 'submit',
    defaultValue: 'Save'
  }
];
